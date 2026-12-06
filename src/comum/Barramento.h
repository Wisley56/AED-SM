#pragma once

#include <gst/gst.h>

// O GStreamer avisa erros e fim de fluxo (EOS) por mensagens no "bus" do pipeline.
// Como o nosso laço principal é o do OpenCV (imshow/waitKey) e não um GMainLoop,
// a gente olha o bus manualmente a cada volta do laço.
//
// Retorna false se apareceu erro ou EOS (aí o programa deve parar ou reconectar).
bool verificarBarramento(GstElement* pipeline);
