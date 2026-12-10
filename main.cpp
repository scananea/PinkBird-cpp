#include <cstdlib>
#include <iostream>
#include "Jogo.h"

int main(int argc, char** argv) {
    int camera = (argc > 1) ? std::atoi(argv[1]) : 0;

    Jogo jogo;
    if (!jogo.iniciar(camera)) {
        std::cerr << "Nao deu pra iniciar o jogo. Aperte ENTER pra sair.\n";
        std::cin.get();
        return 1;
    }
    jogo.executar();
    return 0;
}
