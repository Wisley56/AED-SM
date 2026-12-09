// EduStream - Receptor (computador do aluno)
//
// Conecta no servidor MediaMTX via RTSP, recebe o RTP de vídeo (H.264) e
// áudio (Opus), decodifica e mostra o vídeo numa janela do OpenCV com
// FPS e tempo conectado. O áudio vai direto pra placa de som.
//
// Uso: edustream-rx [ip_do_servidor] [latencia_jitterbuffer_ms] [udp|tcp]
//   ex: edustream-rx 192.168.0.10 200
//   ex: edustream-rx 100.64.0.5 200 tcp   (redes diferentes / VPN)
//
// Tecla q (ou ESC) fecha.

#include <gst/gst.h>
#include <gst/app/gstappsink.h>
#include <opencv2/opencv.hpp>

#include <chrono>
#include <cstdio>
#include <string>

#include "../comum/Barramento.h"
#include "../comum/ContadorFps.h"
#include "../comum/FrameOpenCV.h"

static const char* JANELA = "EduStream - Aluno (q = sair)";

static std::string montarPipeline(const std::string& ip, int latencia, const std::string& transporte) {
    // rtspsrc faz DESCRIBE/SETUP/PLAY e cria um pad pra cada fluxo (vídeo e áudio).
    // "latency" é o tamanho do jitter buffer em ms: quanto maior, mais tolera
    // variação de atraso na rede, mas mais atrasado o aluno vê a aula.
    // "protocols" escolhe se o RTP vem por UDP ou dentro da conexão TCP do RTSP
    // (TCP é o que funciona atrás de roteador/NAT, ex.: alunos em casa).
    std::string p = "rtspsrc name=src location=rtsp://" + ip + ":8554/aula latency=" + std::to_string(latencia) +
                    " protocols=" + transporte + " ";

    // VIDEO: depay -> decodifica -> BGR pro OpenCV
    // sync=true no appsink: o frame só sai na hora certa do relógio, assim
    // fica sincronizado com o áudio (RNF05)
    p += "src. ! queue ! rtph264depay ! avdec_h264 ! videoconvert ! video/x-raw,format=BGR ! "
         "appsink name=video sync=true drop=true max-buffers=1 ";

    // AUDIO
    p += "src. ! queue ! rtpopusdepay ! opusdec ! audioconvert ! audioresample ! autoaudiosink";
    return p;
}

// tela preta com uma mensagem, usada enquanto conecta/reconecta
static void mostrarMensagem(const std::string& msg) {
    cv::Mat tela(480, 640, CV_8UC3, cv::Scalar(30, 30, 30));
    cv::putText(tela, msg, cv::Point(40, 240), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(255, 255, 255), 2);
    cv::imshow(JANELA, tela);
}

int main(int argc, char* argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0); // mensagens aparecem na hora (útil pra gravar log)
    gst_init(&argc, &argv);

    std::string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int latencia = argc > 2 ? atoi(argv[2]) : 200;
    std::string transporte = argc > 3 ? argv[3] : "udp";
    std::string descricao = montarPipeline(ip, latencia, transporte);
    printf("Pipeline:\n%s\n\n", descricao.c_str());

    bool sair = false;

    // laço de reconexão: se a conexão cair (ou o professor ainda não começou),
    // espera 3 s e tenta de novo
    while (!sair) {
        mostrarMensagem("Conectando em " + ip + "...");
        cv::waitKey(1);

        GError* erro = nullptr;
        GstElement* pipeline = gst_parse_launch(descricao.c_str(), &erro);
        if (!pipeline) {
            printf("Nao consegui montar o pipeline: %s\n", erro->message);
            g_error_free(erro);
            return 1;
        }
        GstElement* video = gst_bin_get_by_name(GST_BIN(pipeline), "video");
        gst_element_set_state(pipeline, GST_STATE_PLAYING);

        ContadorFps fps;
        auto inicio = std::chrono::steady_clock::now();
        auto ultimoFrame = inicio;
        auto ultimoLog = inicio;
        bool conectado = true;

        while (conectado && !sair) {
            cv::Mat frame = puxarFrame(GST_APP_SINK(video), 100);
            if (!frame.empty()) {
                ultimoFrame = std::chrono::steady_clock::now();
                fps.novoFrame();
                int seg = (int)std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - inicio).count();

                char texto[96];
                snprintf(texto, sizeof(texto), "FPS: %.1f  |  conectado ha %02d:%02d  |  buffer %d ms",
                         fps.fps(), seg / 60, seg % 60, latencia);
                cv::rectangle(frame, cv::Point(0, frame.rows - 30), cv::Point(frame.cols, frame.rows), cv::Scalar(0, 0, 0), -1);
                cv::putText(frame, texto, cv::Point(10, frame.rows - 10), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
                cv::imshow(JANELA, frame);
            }

            // a cada 5 s escreve o FPS no terminal (fica registrado pros testes)
            if (std::chrono::steady_clock::now() - ultimoLog > std::chrono::seconds(5)) {
                printf("FPS: %.1f\n", fps.fps());
                ultimoLog = std::chrono::steady_clock::now();
            }

            int tecla = cv::waitKey(1);
            if (tecla == 'q' || tecla == 27) sair = true;

            if (!verificarBarramento(pipeline)) conectado = false;

            // Quando o servidor encerra a sessão, o rtspsrc às vezes tenta reconectar
            // sozinho e fica esperando pra sempre, sem mandar erro no bus.
            // Por isso: 5 s sem nenhum frame = conexão perdida, e a gente recria o pipeline.
            if (std::chrono::steady_clock::now() - ultimoFrame > std::chrono::seconds(5)) {
                printf("5 s sem receber video\n");
                conectado = false;
            }
        }

        gst_element_set_state(pipeline, GST_STATE_NULL);
        gst_object_unref(video);
        gst_object_unref(pipeline);

        if (!sair) {
            printf("Conexao perdida, tentando de novo em 3 s...\n");
            mostrarMensagem("Sem transmissao. Tentando de novo...");
            // waitKey em vez de sleep pra janela continuar respondendo
            for (int i = 0; i < 30 && !sair; i++) {
                int tecla = cv::waitKey(100);
                if (tecla == 'q' || tecla == 27) sair = true;
            }
        }
    }

    cv::destroyAllWindows();
    return 0;
}
