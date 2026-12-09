// EduStream - Transmissor (computador do professor)
//
// Captura webcam + microfone, codifica (H.264 e Opus) e publica no servidor
// MediaMTX via RTSP. Uma cópia do vídeo vai para uma janela do OpenCV que
// serve de preview pro professor ver o que está sendo transmitido.
//
// Uso: edustream-tx [ip_do_servidor] [largura] [altura] [udp|tcp]
//   ex: edustream-tx 192.168.0.10 640 480
//   ex: edustream-tx 100.64.0.5 640 480 tcp   (redes diferentes / VPN)
//
// Teclas na janela de preview:
//   m -> muta / desmuta o microfone
//   q -> encerra a aula

#include <gst/gst.h>
#include <gst/app/gstappsink.h>
#include <opencv2/opencv.hpp>

#include <chrono>
#include <cstdio>
#include <string>

#include "../comum/Barramento.h"
#include "../comum/ContadorFps.h"
#include "../comum/FrameOpenCV.h"

static std::string montarPipeline(const std::string& ip, int largura, int altura, const std::string& transporte) {
    std::string url = "rtsp://" + ip + ":8554/aula";
    std::string tamanho = "width=" + std::to_string(largura) + ",height=" + std::to_string(altura);

    // VIDEO
    // - videoscale + videorate garantem o tamanho e 30 fps mesmo que a webcam entregue outro formato
    // - clockoverlay escreve a hora no vídeo (ajuda a ver se o aluno está "ao vivo")
    // - tee divide o vídeo em dois: um ramo pro encoder e outro pro preview
    std::string p =
        "mfvideosrc ! videoconvert ! videoscale ! videorate ! "
        "video/x-raw," + tamanho + ",framerate=30/1 ! "
        "clockoverlay time-format=\"%H:%M:%S\" halignment=right valignment=top font-desc=\"Sans 16\" ! "
        // tempo de transmissão com milissegundos. Serve pra medir a latência: com a
        // janela do professor e a do aluno lado a lado, um print mostra os dois tempos,
        // e a diferença entre eles é o atraso até o aluno
        "timeoverlay time-mode=running-time halignment=center valignment=top font-desc=\"Sans 20\" ! "
        "tee name=t ";

    // ramo do encoder
    // - tune=zerolatency: sem isso o x264 segura vários frames pra comprimir melhor e a latência vai pra uns 3 s
    // - speed-preset=ultrafast: gasta menos CPU (o notebook do professor não é servidor)
    // - key-int-max=30: um quadro-chave (I-frame) por segundo; aluno que entra no meio
    //   da aula só consegue decodificar a partir de um I-frame, então espera no máx. ~1 s
    // - bitrate em kbit/s
    p += "t. ! queue ! x264enc tune=zerolatency speed-preset=ultrafast bitrate=1500 key-int-max=30 ! "
         "video/x-h264,profile=baseline ! queue ! s. ";
    // (os queue antes do "s." evitam o aviso "Impossible to configure latency" do GStreamer)

    // ramo do preview: leaky + max-buffers=1 pra preview nunca atrasar o envio
    p += "t. ! queue leaky=downstream max-size-buffers=2 ! videoconvert ! video/x-raw,format=BGR ! "
         "appsink name=preview sync=false drop=true max-buffers=1 ";

    // AUDIO
    // - wasapisrc: captura do microfone no Windows
    // - volume: usado pra mutar (propriedade mute)
    // - opusenc 64 kbit/s: bom pra voz e com pouco atraso de codificação
    p += "wasapisrc ! audioconvert ! audioresample ! volume name=vol ! opusenc bitrate=64000 ! queue ! s. ";

    // SAIDA: rtspclientsink faz ANNOUNCE/RECORD no servidor e manda o RTP
    // - udp: RTP em pacotes UDP separados (menor atraso, padrão na rede local)
    // - tcp: RTP vai "dentro" da própria conexão RTSP; passa melhor por NAT/roteador,
    //        mas um pacote perdido segura os seguintes (retransmissão do TCP)
    p += "rtspclientsink name=s protocols=" + transporte + " location=" + url;

    return p;
}

int main(int argc, char* argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0); // mensagens aparecem na hora (útil pra gravar log)
    gst_init(&argc, &argv);

    std::string ip = argc > 1 ? argv[1] : "127.0.0.1";
    int largura = argc > 2 ? atoi(argv[2]) : 640;
    int altura = argc > 3 ? atoi(argv[3]) : 480;
    std::string transporte = argc > 4 ? argv[4] : "udp";

    std::string descricao = montarPipeline(ip, largura, altura, transporte);
    printf("Pipeline:\n%s\n\n", descricao.c_str());

    GError* erro = nullptr;
    GstElement* pipeline = gst_parse_launch(descricao.c_str(), &erro);
    if (!pipeline) {
        printf("Nao consegui montar o pipeline: %s\n", erro->message);
        g_error_free(erro);
        return 1;
    }

    GstElement* preview = gst_bin_get_by_name(GST_BIN(pipeline), "preview");
    GstElement* volume = gst_bin_get_by_name(GST_BIN(pipeline), "vol");

    if (gst_element_set_state(pipeline, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE) {
        printf("Falha ao iniciar a transmissao (o servidor esta rodando?)\n");
        verificarBarramento(pipeline);
        return 1;
    }
    printf("Aula iniciada em rtsp://%s:8554/aula\n", ip.c_str());

    ContadorFps fps;
    bool mutado = false;
    bool rodando = true;
    auto ultimoLog = std::chrono::steady_clock::now();

    while (rodando) {
        cv::Mat frame = puxarFrame(GST_APP_SINK(preview), 100);
        if (!frame.empty()) {
            fps.novoFrame();

            // a cada 5 s escreve o FPS da captura no terminal (registro dos testes)
            if (std::chrono::steady_clock::now() - ultimoLog > std::chrono::seconds(5)) {
                printf("FPS captura: %.1f\n", fps.fps());
                ultimoLog = std::chrono::steady_clock::now();
            }

            // informações na tela de preview (não vão pro aluno, só pro professor)
            cv::circle(frame, cv::Point(20, 25), 8, cv::Scalar(0, 0, 255), -1);
            cv::putText(frame, "AO VIVO", cv::Point(35, 32), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 255), 2);
            char texto[64];
            snprintf(texto, sizeof(texto), "FPS: %.1f", fps.fps());
            cv::putText(frame, texto, cv::Point(10, frame.rows - 40), cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);
            cv::putText(frame, mutado ? "Microfone: MUDO" : "Microfone: ligado", cv::Point(10, frame.rows - 15),
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, mutado ? cv::Scalar(0, 0, 255) : cv::Scalar(0, 255, 0), 2);

            cv::imshow("EduStream - Professor (m = mudo, q = sair)", frame);
        }

        int tecla = cv::waitKey(1);
        if (tecla == 'q' || tecla == 27) {
            rodando = false;
        } else if (tecla == 'm') {
            mutado = !mutado;
            g_object_set(volume, "mute", mutado, NULL);
            printf(mutado ? "Microfone mutado\n" : "Microfone ligado\n");
        }

        if (!verificarBarramento(pipeline)) rodando = false;
    }

    printf("Encerrando a aula...\n");
    gst_element_set_state(pipeline, GST_STATE_NULL);
    gst_object_unref(preview);
    gst_object_unref(volume);
    gst_object_unref(pipeline);
    cv::destroyAllWindows();
    return 0;
}
