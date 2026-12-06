#include "FrameOpenCV.h"

cv::Mat puxarFrame(GstAppSink* appsink, int timeoutMs) {
    GstSample* sample = gst_app_sink_try_pull_sample(appsink, (GstClockTime)timeoutMs * GST_MSECOND);
    if (!sample) return cv::Mat();

    // largura e altura vêm das caps do sample
    GstCaps* caps = gst_sample_get_caps(sample);
    GstStructure* s = gst_caps_get_structure(caps, 0);
    int largura = 0, altura = 0;
    gst_structure_get_int(s, "width", &largura);
    gst_structure_get_int(s, "height", &altura);

    GstBuffer* buffer = gst_sample_get_buffer(sample);
    GstMapInfo map;
    cv::Mat frame;

    if (gst_buffer_map(buffer, &map, GST_MAP_READ)) {
        // passo da linha = tamanho total / altura (o GStreamer pode alinhar as linhas)
        size_t passo = map.size / altura;
        cv::Mat tmp(altura, largura, CV_8UC3, (void*)map.data, passo);
        frame = tmp.clone(); // clone porque o buffer é liberado logo abaixo
        gst_buffer_unmap(buffer, &map);
    }

    gst_sample_unref(sample);
    return frame;
}
