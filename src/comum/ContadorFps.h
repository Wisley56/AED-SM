#pragma once

#include <chrono>

// Conta quantos frames chegaram e recalcula o FPS a cada 1 segundo.
// Usado na janela do transmissor e do receptor para conferir o RNF02.
class ContadorFps {
public:
    void novoFrame();
    double fps() const { return fpsAtual; }

private:
    using Relogio = std::chrono::steady_clock;

    Relogio::time_point inicio = Relogio::now();
    int frames = 0;
    double fpsAtual = 0.0;
};
