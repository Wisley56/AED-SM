#include "Barramento.h"

#include <cstdio>

bool verificarBarramento(GstElement* pipeline) {
    GstBus* bus = gst_element_get_bus(pipeline);
    bool ok = true;

    // pop_filtered não bloqueia: se não tiver mensagem, devolve NULL na hora
    GstMessage* msg;
    while ((msg = gst_bus_pop_filtered(bus, (GstMessageType)(GST_MESSAGE_ERROR | GST_MESSAGE_EOS | GST_MESSAGE_WARNING))) != nullptr) {
        GError* erro = nullptr;
        gchar* detalhes = nullptr;

        switch (GST_MESSAGE_TYPE(msg)) {
        case GST_MESSAGE_ERROR:
            gst_message_parse_error(msg, &erro, &detalhes);
            printf("[ERRO] %s: %s\n", GST_OBJECT_NAME(msg->src), erro->message);
            if (detalhes) printf("       %s\n", detalhes);
            ok = false;
            break;
        case GST_MESSAGE_WARNING:
            gst_message_parse_warning(msg, &erro, &detalhes);
            printf("[AVISO] %s: %s\n", GST_OBJECT_NAME(msg->src), erro->message);
            break;
        case GST_MESSAGE_EOS:
            printf("Fim do fluxo (EOS)\n");
            ok = false;
            break;
        default:
            break;
        }

        if (erro) g_error_free(erro);
        g_free(detalhes);
        gst_message_unref(msg);
    }

    gst_object_unref(bus);
    return ok;
}
