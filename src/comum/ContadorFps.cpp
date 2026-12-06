#include "ContadorFps.h"

void ContadorFps::novoFrame() {
    frames++;
    double segundos = std::chrono::duration<double>(Relogio::now() - inicio).count();
    if (segundos >= 1.0) {
        fpsAtual = frames / segundos;
        frames = 0;
        inicio = Relogio::now();
    }
}
