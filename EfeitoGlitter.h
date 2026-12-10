#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>
#include "Desenho.h"
#include "Tema.h"

class EfeitoGlitter {
public:
    EfeitoGlitter(int larguraTela, int alturaTela)
        : largura(larguraTela), altura(alturaTela), sorteio(std::random_device{}()) {}

    void atualizar(double dt) {
        contadorAmbiente += dt * quantidadeAmbiente;
        while (contadorAmbiente >= 1.0) {
            criarAmbiente();
            contadorAmbiente -= 1.0;
        }

        for (Particula& p : particulas) {
            p.posicao += p.velocidade * static_cast<float>(dt);
            p.velocidade.y += p.gravidade * static_cast<float>(dt);
            p.vida -= static_cast<float>(dt);
            p.fase += static_cast<float>(dt) * 9.0f;
        }
        particulas.erase(std::remove_if(particulas.begin(), particulas.end(),
                         [this](const Particula& p) { return p.vida <= 0 || p.posicao.y > altura + 30; }),
                         particulas.end());
    }

    void desenhar(cv::Mat& tela) const {
        for (const Particula& p : particulas) {
            float sumindo = std::min(1.0f, p.vida / (p.vidaMaxima * 0.5f));
            float piscando = 0.65f + 0.35f * std::sin(p.fase);
            float tam = p.tamanho * sumindo * piscando;
            if (p.formato == 0)      Desenho::brilho(tela, p.posicao, tam, p.cor);
            else if (p.formato == 1) Desenho::coracao(tela, p.posicao, tam * 1.4f, p.cor);
            else cv::circle(tela, p.posicao, std::max(1, cvRound(tam * 0.35f)), p.cor, cv::FILLED, cv::LINE_AA);
        }
    }

    void explosao(cv::Point2f onde, int quantidade) {
        for (int i = 0; i < quantidade; ++i) {
            float ang = aleatorio(0.0f, 2.0f * static_cast<float>(CV_PI));
            float vel = aleatorio(80.0f, 320.0f);
            adicionar(onde, { std::cos(ang) * vel, std::sin(ang) * vel }, 250.0f,
                      aleatorio(0.6f, 1.2f), aleatorio(5.0f, 13.0f));
        }
    }
    void rastro(cv::Point2f onde, double dt) {
        contadorRastro += dt * 30.0;
        while (contadorRastro >= 1.0) {
            adicionar({ onde.x - 30 + aleatorio(-8.f, 8.f), onde.y + aleatorio(-12.f, 12.f) },
                      { aleatorio(-140.f, -60.f), aleatorio(-30.f, 30.f) }, 40.0f,
                      aleatorio(0.3f, 0.6f), aleatorio(3.0f, 7.0f));
            contadorRastro -= 1.0;
        }
    }

    void definirQuantidadeAmbiente(double porSegundo) { quantidadeAmbiente = porSegundo; }
    void limpar() { particulas.clear(); }

private:
    struct Particula {
        cv::Point2f posicao, velocidade;
        float gravidade, vida, vidaMaxima, tamanho, fase;
        cv::Scalar cor;
        int formato;  // 0 = estrelinha, 1 = coracao, 2 = bolinha
    };

    void adicionar(cv::Point2f pos, cv::Point2f vel, float gravidade, float vida, float tamanho) {
        int n = static_cast<int>(aleatorio(0.0f, 6.0f)); 
        int formato = (n <= 2) ? 0 : (n == 3 ? 1 : 2);
        particulas.push_back({ pos, vel, gravidade, vida, vida, tamanho, aleatorio(0.f, 6.f), corAleatoria(), formato });
    }

    void criarAmbiente() {
        adicionar({ aleatorio(0.f, static_cast<float>(largura)), -10.f },
                  { aleatorio(-15.f, 15.f), aleatorio(40.f, 110.f) },
                  0.0f, aleatorio(4.f, 9.f), aleatorio(4.f, 10.f));
    }

    cv::Scalar corAleatoria() {
        static const cv::Scalar cores[] = { Tema::BRANCO, Tema::ROSA_CLARO, Tema::ROSA_CHOQUE,
                                            Tema::DOURADO, Tema::LILAS, Tema::ROSA_BEBE };
        return cores[static_cast<int>(aleatorio(0.0f, 5.99f))];
    }

    float aleatorio(float minimo, float maximo) {
        std::uniform_real_distribution<float> dist(minimo, maximo);
        return dist(sorteio);
    }

    int largura, altura;
    std::vector<Particula> particulas;
    std::mt19937 sorteio;
    double quantidadeAmbiente = 10.0, contadorAmbiente = 0.0, contadorRastro = 0.0;
};
