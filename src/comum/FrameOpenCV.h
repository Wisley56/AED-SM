#pragma once

#include <gst/app/gstappsink.h>
#include <opencv2/core.hpp>

// Pega o próximo frame do appsink e copia para um cv::Mat (formato BGR).
// Espera no máximo timeoutMs; se não chegou frame, retorna um Mat vazio.
//
// O appsink precisa estar com caps video/x-raw,format=BGR, que é o formato que o OpenCV usa.
cv::Mat puxarFrame(GstAppSink* appsink, int timeoutMs);
