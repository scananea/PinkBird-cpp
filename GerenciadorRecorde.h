#pragma once
#include <fstream>
#include <iostream>
#include <string>

class GerenciadorRecorde {
public:
    explicit GerenciadorRecorde(std::string caminhoArquivo) : caminho(std::move(caminhoArquivo)) {
        carregar();
    }

    int carregar() {
        std::ifstream arquivo(caminho);
        if (!(arquivo >> recorde) || recorde < 0) recorde = 0; 
        return recorde;
    }

    bool salvar() const {
        std::ofstream arquivo(caminho, std::ios::trunc);
        if (!arquivo) {
            std::cerr << "[Erro] Nao deu pra salvar o recorde em " << caminho << "\n";
            return false;
        }
        arquivo << recorde << "\n";
        return true;
    }

    bool tentarAtualizar(int pontos) {
        if (pontos <= recorde) return false;
        recorde = pontos;
        salvar();
        return true;
    }

    void zerar() {
        recorde = 0;
        salvar();
    }

    int getRecorde() const { return recorde; }
    const std::string& getCaminho() const { return caminho; }

private:
    std::string caminho;
    int recorde = 0;
};
