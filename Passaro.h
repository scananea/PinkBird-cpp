#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include "Desenho.h"
#include "Tema.h"

class Passaro {
public:
    explicit Passaro(int tam = 100) : tamanho(tam) {}

    bool carregarImagem(const std::string& caminho) {
        cv::Mat img = cv::imread(caminho, cv::IMREAD_UNCHANGED); 
        bool deuCerto = !img.empty() && img.channels() == 4;
        if (!deuCerto) {
            std::cerr << "[Aviso] Nao achei " << caminho << ", vou usar um passarinho desenhado.\n";
            img = criarImagemPadrao(256);
        }
        imagem = Desenho::redimensionar(img, tamanho);
        return deuCerto;
    }

    void reiniciar(cv::Point2f inicio) {
        posicao = alvo = inicio;
        velocidadeY = 0.0f;
        angulo = 0.0f;
    }

    void definirAlvo(cv::Point2f novoAlvo) { alvo = novoAlvo; }

    void atualizar(double dt) {
        if (dt <= 0) return;
        float yAntes = posicao.y;

        float fator = static_cast<float>(std::min(1.0, dt * VELOCIDADE_SEGUIR));
        posicao += (alvo - posicao) * fator;
        limitarNaTela();

        float vy = static_cast<float>((posicao.y - yAntes) / dt);
        velocidadeY = velocidadeY * 0.7f + vy * 0.3f;

        float anguloDesejado = std::clamp(-velocidadeY * 0.06f, -ANGULO_MAXIMO, ANGULO_MAXIMO);
        angulo += (anguloDesejado - angulo) * 0.25f;
    }

    void flutuar(cv::Point2f centro, double tempo) {
        definirAlvo({ centro.x, centro.y + static_cast<float>(std::sin(tempo * 3.0) * 18.0) });
    }

    void desenhar(cv::Mat& tela) const {
        cv::Mat girada = Desenho::girarImagem(imagem, angulo);
        Desenho::colarImagem(tela, girada, cv::Point(cvRound(posicao.x), cvRound(posicao.y)));
    }

    float getRaio() const { return tamanho * 0.33f; }
    cv::Point2f getPosicao() const { return posicao; }
    int getTamanho() const { return tamanho; }

private:
    void limitarNaTela() {
        float metade = tamanho * 0.5f;
        posicao.x = std::clamp(posicao.x, metade, Tema::LARGURA - metade);
        posicao.y = std::clamp(posicao.y, metade, Tema::ALTURA - metade);
    }

    //desenha um passarinho padrao, caso nao consiga carregar a imagem do disco
    static cv::Mat criarImagemPadrao(int t) {
        cv::Mat img(t, t, CV_8UC4, cv::Scalar(0, 0, 0, 0));
        auto opaca = [](const cv::Scalar& c) { return cv::Scalar(c[0], c[1], c[2], 255); };
        cv::Point centro(t / 2, t / 2 + t / 20);
        int r = t * 3 / 10;
        cv::circle(img, centro, r, opaca(Tema::ROSA_CHOQUE), cv::FILLED, cv::LINE_AA);
        cv::circle(img, centro, r, opaca(Tema::ROSA_FORTE), t / 40, cv::LINE_AA);
        cv::ellipse(img, { centro.x - r / 2, centro.y + r / 6 }, { r / 2, r / 3 }, -15, 0, 360,
                    opaca(Tema::ROSA_CLARO), cv::FILLED, cv::LINE_AA);
        cv::circle(img, { centro.x + r / 3, centro.y - r / 4 }, r / 4, opaca(Tema::BRANCO), cv::FILLED, cv::LINE_AA);
        cv::circle(img, { centro.x + r / 3 + r / 12, centro.y - r / 4 }, r / 7, opaca(Tema::AMEIXA), cv::FILLED, cv::LINE_AA);
        std::vector<cv::Point> bico = { { centro.x + r - 4, centro.y - r / 8 },
                                        { centro.x + r + r / 2, centro.y + r / 12 },
                                        { centro.x + r - 4, centro.y + r / 4 } };
        cv::fillPoly(img, std::vector<std::vector<cv::Point>>{ bico }, opaca(Tema::DOURADO), cv::LINE_AA);
        return img;
    } // metodo feito por IA 

    static constexpr double VELOCIDADE_SEGUIR = 16.0;  
    static constexpr float  ANGULO_MAXIMO     = 30.0f;

    cv::Mat imagem;
    int tamanho;
    cv::Point2f posicao{ Tema::LARGURA / 2.0f, Tema::ALTURA / 2.0f };
    cv::Point2f alvo{ Tema::LARGURA / 2.0f, Tema::ALTURA / 2.0f };
    float velocidadeY = 0.0f;
    float angulo = 0.0f;
};
