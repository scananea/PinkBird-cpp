#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>
#include "Cano.h"
#include "Tema.h"

class GerenciadorCanos {
public:
    GerenciadorCanos(int larguraDaTela, int alturaDaTela)
        : larguraTela(larguraDaTela), alturaTela(alturaDaTela), sorteio(std::random_device{}()) {
        reiniciar();
    }

    void reiniciar() {
        canos.clear();
        velocidade = VELOCIDADE_INICIAL;
        ultimoCentro = alturaTela / 2.0f;
    }

    void atualizar(double dt, int pontos) {
        velocidade = calcularVelocidade(pontos);
        pontosAtuais = pontos;

        for (Cano& c : canos) c.mover(velocidade, dt);

        // remove os canos que ja sairam da tela
        canos.erase(std::remove_if(canos.begin(), canos.end(),
                                   [](const Cano& c) { return c.saiuDaTela(); }),
                    canos.end());

        if (canos.empty() || canos.back().getX() < larguraTela - DISTANCIA_ENTRE_CANOS)
            criarCano();
    }

    void desenhar(cv::Mat& tela) const {
        for (const Cano& c : canos) c.desenhar(tela);
    }

    bool verificarColisao(cv::Point2f centro, float raio) const {
        for (const Cano& c : canos)
            if (c.colideCom(centro, raio)) return true;
        return false;
    }

    int contarUltrapassados(float xPassaro) {
        int quantidade = 0;
        for (Cano& c : canos) {
            if (!c.jaPontuou() && c.foiUltrapassado(xPassaro)) {
                c.marcarPonto();
                ++quantidade;
            }
        }
        return quantidade;
    }

    float getVelocidade() const { return velocidade; }

    int getNivel() const {
        float t = (velocidade - VELOCIDADE_INICIAL) / (VELOCIDADE_MAXIMA - VELOCIDADE_INICIAL);
        return 1 + static_cast<int>(std::round(t * 9));
    }

private:
    float calcularVelocidade(int pontos) const {
        return std::min(VELOCIDADE_MAXIMA, VELOCIDADE_INICIAL + AUMENTO_POR_PONTO * pontos);
    }

    //buraco< de acordo com a pontuacao 
    float sortearAlturaBuraco() {
        float maior = std::max(BURACO_MINIMO + 20.0f, 330.0f - pontosAtuais * 4.0f);
        float menor = std::max(BURACO_MINIMO, maior - 60.0f);
        std::uniform_real_distribution<float> dist(menor, maior);
        return dist(sorteio);
    }

    float sortearCentroBuraco(float alturaBuraco) {
        float margem = alturaBuraco / 2.0f + 40.0f;
        float minimo = margem, maximo = alturaTela - margem;
        std::uniform_real_distribution<float> dist(minimo, maximo);
        float centro = dist(sorteio);

        if (std::abs(centro - ultimoCentro) < DIFERENCA_MINIMA) {
            bool cabeEmbaixo = ultimoCentro + DIFERENCA_MINIMA <= maximo;
            bool cabeEmCima = ultimoCentro - DIFERENCA_MINIMA >= minimo;
            if (cabeEmbaixo && (centro >= ultimoCentro || !cabeEmCima))
                centro = ultimoCentro + DIFERENCA_MINIMA;
            else
                centro = ultimoCentro - DIFERENCA_MINIMA;
        }
        centro = std::clamp(centro, minimo, maximo);
        ultimoCentro = centro;
        return centro;
    }

    void criarCano() {
        float altura = sortearAlturaBuraco();
        float centro = sortearCentroBuraco(altura);
        canos.emplace_back(static_cast<float>(larguraTela + 40), centro, altura, LARGURA_CANO, alturaTela);
    }

    static constexpr float VELOCIDADE_INICIAL    = 220.0f;  
    static constexpr float AUMENTO_POR_PONTO     = 14.0f;
    static constexpr float VELOCIDADE_MAXIMA     = 620.0f;
    static constexpr int   LARGURA_CANO          = 100;
    static constexpr int   DISTANCIA_ENTRE_CANOS = 420;
    static constexpr float BURACO_MINIMO         = 200.0f;
    static constexpr float DIFERENCA_MINIMA      = 140.0f;  

    int larguraTela, alturaTela;
    std::vector<Cano> canos;
    float velocidade = VELOCIDADE_INICIAL;
    float ultimoCentro = 0.0f;
    int pontosAtuais = 0;
    std::mt19937 sorteio;
};
