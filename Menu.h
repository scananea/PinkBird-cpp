#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include "Desenho.h"
#include "Tema.h"

class Menu {
public:
    Menu(int larguraTela, int alturaTela) : largura(larguraTela), altura(alturaTela) {}

    void desenharPrincipal(cv::Mat& tela, bool somLigado, bool espelhoLigado, double tempo) const {
        desenharTitulo(tela, "Flap Bird", 135, 3.0, tempo);
        Desenho::textoCentralizado(tela, "~ voe com o seu rostinho ~", largura / 2, 190, Tema::FONTE_TEXTO,
                                   0.85, Tema::BRANCO, Tema::AMEIXA, 2);

        cv::Rect caixa(largura / 2 - 250, 375, 500, 300);
        Desenho::painel(tela, caixa, Tema::ROSA_BEBE, 0.82, Tema::ROSA_CHOQUE, 30, 4);

        int y = caixa.y + 52;
        int x = caixa.x + 40;
        desenharOpcao(tela, x, y,       "ESPACO", "Jogar");
        desenharOpcao(tela, x, y + 52,  "S",      std::string("Som: ") + (somLigado ? "ligado" : "desligado"));
        desenharOpcao(tela, x, y + 104, "E",      std::string("Espelho: ") + (espelhoLigado ? "ligado" : "desligado"));
        desenharOpcao(tela, x, y + 156, "R",      "Zerar recorde");
        desenharOpcao(tela, x, y + 208, "ESC",    "Sair");

        enfeitar(tela, caixa, tempo);
    }

    void desenharContagem(cv::Mat& tela, int numero) const {
        Desenho::textoCentralizado(tela, std::to_string(numero), largura / 2, altura / 2 + 60,
                                   Tema::FONTE_TEXTO, 6.0, Tema::ROSA_CHOQUE, Tema::BRANCO, 10);
        Desenho::textoCentralizado(tela, "posicione o nariz no passarinho!", largura / 2, altura / 2 + 130,
                                   Tema::FONTE_TEXTO, 0.9, Tema::BRANCO, Tema::AMEIXA, 2);
    }

    void desenharVoa(cv::Mat& tela) const {
        Desenho::textoCentralizado(tela, "Voa!", largura / 2, altura / 2 + 40, Tema::FONTE_TITULO, 4.0,
                                   Tema::ROSA_CHOQUE, Tema::BRANCO, 6);
    }

    void desenharPausa(cv::Mat& tela) const {
        cv::Rect caixa(largura / 2 - 220, altura / 2 - 90, 440, 180);
        Desenho::painel(tela, caixa, Tema::ROSA_BEBE, 0.85, Tema::ROSA_CHOQUE, 30, 4);
        Desenho::textoCentralizado(tela, "Pausado", largura / 2, caixa.y + 85, Tema::FONTE_TITULO, 2.0,
                                   Tema::ROSA_FORTE, Tema::BRANCO, 3);
        Desenho::textoCentralizado(tela, "P para continuar", largura / 2, caixa.y + 140, Tema::FONTE_TEXTO,
                                   0.8, Tema::AMEIXA, Tema::BRANCO, 1);
    }

    void desenharRostoPerdido(cv::Mat& tela, double tempo) const {
        cv::Rect caixa(largura / 2 - 260, altura / 2 - 90, 520, 180);
        Desenho::painel(tela, caixa, Tema::ROSA_BEBE, 0.85, Tema::LILAS, 30, 4);
        Desenho::textoCentralizado(tela, "Cade voce?", largura / 2, caixa.y + 85, Tema::FONTE_TITULO, 2.0,
                                   Tema::ROSA_FORTE, Tema::BRANCO, 3);
        Desenho::textoCentralizado(tela, "volte para a frente da camera <3", largura / 2, caixa.y + 140,
                                   Tema::FONTE_TEXTO, 0.8, Tema::AMEIXA, Tema::BRANCO, 1);
        float tam = static_cast<float>(16 + 4 * std::sin(tempo * 6)) * 1.6f;
        Desenho::coracao(tela, { caixa.x + 40.0f, caixa.y + 40.0f }, tam, Tema::ROSA_CHOQUE);
        Desenho::coracao(tela, { caixa.br().x - 40.0f, caixa.y + 40.0f }, tam, Tema::ROSA_CHOQUE);
    }

    void desenharFimDeJogo(cv::Mat& tela, int pontos, int recorde, bool novoRecorde, double tempo) const {
        cv::Rect caixa(largura / 2 - 270, 150, 540, 420);
        Desenho::painel(tela, caixa, Tema::ROSA_BEBE, 0.88, Tema::ROSA_CHOQUE, 34, 4);

        desenharTitulo(tela, "Fim de jogo!", caixa.y + 95, 2.2, tempo);
        Desenho::textoCentralizado(tela, "Pontos: " + std::to_string(pontos), largura / 2, caixa.y + 170,
                                   Tema::FONTE_TEXTO, 1.3, Tema::ROSA_FORTE, Tema::BRANCO, 3);
        Desenho::textoCentralizado(tela, "Recorde: " + std::to_string(recorde), largura / 2, caixa.y + 225,
                                   Tema::FONTE_TEXTO, 1.0, Tema::AMEIXA, Tema::BRANCO, 2);

        if (novoRecorde) {
            double pulso = 1.0 + 0.08 * std::sin(tempo * 8.0);
            Desenho::textoCentralizado(tela, "NOVO RECORDE!", largura / 2, caixa.y + 290, Tema::FONTE_TEXTO,
                                       1.2 * pulso, Tema::DOURADO, Tema::AMEIXA, 3);
        }

        Desenho::textoCentralizado(tela, "ESPACO  jogar de novo", largura / 2, caixa.y + 350,
                                   Tema::FONTE_TEXTO, 0.75, Tema::ROSA_FORTE, Tema::BRANCO, 2);
        Desenho::textoCentralizado(tela, "M  menu      ESC  sair", largura / 2, caixa.y + 390,
                                   Tema::FONTE_TEXTO, 0.7, Tema::AMEIXA, Tema::BRANCO, 1);
        enfeitar(tela, caixa, tempo);
    }

private:
    void desenharTitulo(cv::Mat& tela, const std::string& txt, int y, double escala, double tempo) const {
        Desenho::textoCentralizado(tela, txt, largura / 2 + 4, y + 4, Tema::FONTE_TITULO, escala,
                                   Tema::AMEIXA, Tema::AMEIXA, 5);
        Desenho::textoCentralizado(tela, txt, largura / 2, y, Tema::FONTE_TITULO, escala,
                                   Tema::ROSA_CHOQUE, Tema::BRANCO, 5);

        int metade = Desenho::larguraTexto(txt, Tema::FONTE_TITULO, escala, 5) / 2;
        float tam = static_cast<float>(16 + 6 * std::sin(tempo * 5));
        float meio = largura / 2.0f;
        Desenho::brilho(tela, { meio - metade - 30, y - 40.0f }, tam, Tema::DOURADO);
        Desenho::brilho(tela, { meio + metade + 30, y - 55.0f }, tam * 0.8f, Tema::BRANCO);
        Desenho::brilho(tela, { meio + metade + 15, y + 5.0f }, tam * 0.6f, Tema::DOURADO);
    }

    void desenharOpcao(cv::Mat& tela, int x, int y, const std::string& tecla, const std::string& texto) const {
        int larguraBotao = std::max(52, Desenho::larguraTexto(tecla, Tema::FONTE_TEXTO, 0.7, 2) + 26);
        Desenho::retanguloArredondado(tela, cv::Rect(x, y - 30, larguraBotao, 40), Tema::ROSA_CHOQUE, 20);
        cv::putText(tela, tecla, { x + 13, y - 2 }, Tema::FONTE_TEXTO, 0.7, Tema::BRANCO, 2, cv::LINE_AA);
        cv::putText(tela, texto, { x + larguraBotao + 20, y - 1 }, Tema::FONTE_TEXTO, 0.9, Tema::AMEIXA, 2, cv::LINE_AA);
    }

    void enfeitar(cv::Mat& tela, const cv::Rect& caixa, double tempo) const {
        float tam = static_cast<float>(26 + 3 * std::sin(tempo * 4));
        float esq = static_cast<float>(caixa.x), dir = static_cast<float>(caixa.br().x);
        float cima = static_cast<float>(caixa.y), baixo = static_cast<float>(caixa.br().y);
        Desenho::coracao(tela, { esq, cima }, tam, Tema::ROSA_FORTE);
        Desenho::coracao(tela, { dir, cima }, tam, Tema::ROSA_FORTE);
        Desenho::brilho(tela, { esq, baixo }, tam * 0.6f, Tema::DOURADO);
        Desenho::brilho(tela, { dir, baixo }, tam * 0.6f, Tema::DOURADO);
    }

    int largura, altura;
};
