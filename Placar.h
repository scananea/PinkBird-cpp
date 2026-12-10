#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include "Desenho.h"
#include "GerenciadorRecorde.h"
#include "Tema.h"

class Placar {
public:
    explicit Placar(GerenciadorRecorde& gerenciador) : recordes(gerenciador) {}

    void definirIcones(const cv::Mat& coracao, const cv::Mat& coroa) {
        iconeCoracao = Desenho::redimensionar(coracao, 44);
        iconeCoroa = Desenho::redimensionar(coroa, 44);
    }

    void reiniciar() {
        pontos = 0;
        bateuORecorde = false;
        recordeNoInicio = recordes.getRecorde();
    }

    bool somarPonto() {
        ++pontos;
        bool primeiraVez = !bateuORecorde && pontos > recordeNoInicio;
        if (pontos > recordeNoInicio) bateuORecorde = true;
        recordes.tentarAtualizar(pontos);
        return primeiraVez;
    }

    void finalizarPartida() { recordes.tentarAtualizar(pontos); }

    int getPontos() const { return pontos; }
    int getRecorde() const { return std::max(recordes.getRecorde(), pontos); }
    bool bateuRecorde() const { return bateuORecorde; }

    void desenhar(cv::Mat& tela, double tempo) const {
        desenharEtiqueta(tela, { 20, 20 }, iconeCoracao, "Pontos: " + std::to_string(pontos));

        std::string txtRecorde = "Recorde: " + std::to_string(getRecorde());
        int largura = larguraEtiqueta(txtRecorde);
        desenharEtiqueta(tela, { tela.cols - largura - 20, 20 }, iconeCoroa, txtRecorde);

        if (bateuORecorde) desenharAvisoRecorde(tela, tempo);
    }

    void desenharAvisoRecorde(cv::Mat& tela, double tempo) const {
        double pulso = 1.0 + 0.08 * std::sin(tempo * 8.0);
        int meio = tela.cols / 2;
        Desenho::textoCentralizado(tela, "NOVO RECORDE!", meio, 120, Tema::FONTE_TEXTO, 1.3 * pulso,
                                   Tema::DOURADO, Tema::AMEIXA, 3);
        float tam = static_cast<float>(14 + 5 * std::sin(tempo * 10.0));
        Desenho::brilho(tela, { meio - 230.0f, 105.0f }, tam, Tema::DOURADO);
        Desenho::brilho(tela, { meio + 230.0f, 105.0f }, tam, Tema::DOURADO);
    }

private:
    static int larguraEtiqueta(const std::string& txt) {
        return 70 + Desenho::larguraTexto(txt, Tema::FONTE_TEXTO, 0.9, 2) + 22;
    }

    void desenharEtiqueta(cv::Mat& tela, cv::Point canto, const cv::Mat& icone, const std::string& txt) const {
        cv::Rect r(canto.x, canto.y, larguraEtiqueta(txt), 60);
        Desenho::painel(tela, r, Tema::ROSA_BEBE, 0.85, Tema::ROSA_CHOQUE, 30, 3);
        Desenho::colarImagem(tela, icone, { r.x + 38, r.y + r.height / 2 });
        Desenho::texto(tela, txt, { r.x + 70, r.y + 41 }, Tema::FONTE_TEXTO, 0.9,
                       Tema::ROSA_FORTE, Tema::BRANCO, 2);
    }

    GerenciadorRecorde& recordes;
    int pontos = 0;
    int recordeNoInicio = 0;
    bool bateuORecorde = false;
    cv::Mat iconeCoracao, iconeCoroa;
};
