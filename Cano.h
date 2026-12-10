#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include "Desenho.h"
#include "Tema.h"

// o par de canos(cima e baixo)) com o buraco no meio
class Cano {
public:
    Cano(float posX, float centroDoBuraco, float alturaDoBuraco, int larguraCano, int alturaDaTela)
        : x(posX), centroBuraco(centroDoBuraco), alturaBuraco(alturaDoBuraco),
          largura(larguraCano), alturaTela(alturaDaTela) {}

    // anda p esquerda
    void mover(float velocidade, double dt) { x -= static_cast<float>(velocidade * dt); }

    cv::Rect retanguloCima() const {
        int h = cvRound(centroBuraco - alturaBuraco / 2.0f);
        return cv::Rect(cvRound(x), 0, largura, std::max(0, h));
    }

    cv::Rect retanguloBaixo() const {
        int y = cvRound(centroBuraco + alturaBuraco / 2.0f);
        return cv::Rect(cvRound(x), y, largura, std::max(0, alturaTela - y));
    }

    bool colideCom(cv::Point2f centro, float raio) const {
        return circuloBateNoRetangulo(centro, raio, retanguloCima()) ||
               circuloBateNoRetangulo(centro, raio, retanguloBaixo()) ||
               circuloBateNoRetangulo(centro, raio, retanguloTampa(true)) ||
               circuloBateNoRetangulo(centro, raio, retanguloTampa(false));
    }

    bool foiUltrapassado(float xPassaro) const { return x + largura < xPassaro; }
    bool saiuDaTela() const { return x + largura + EXTRA_TAMPA < 0; }

    bool jaPontuou() const { return pontuou; }
    void marcarPonto() { pontuou = true; }

    float getX() const { return x; }
    float getCentroBuraco() const { return centroBuraco; }

    void desenhar(cv::Mat& tela) const {
        desenharCorpo(tela, retanguloCima());
        desenharCorpo(tela, retanguloBaixo());
        desenharTampa(tela, retanguloTampa(true));
        desenharTampa(tela, retanguloTampa(false));
    }

private:
    
    cv::Rect retanguloTampa(bool deCima) const {
        int xt = cvRound(x) - EXTRA_TAMPA / 2;
        int lt = largura + EXTRA_TAMPA;
        if (deCima) return cv::Rect(xt, cvRound(centroBuraco - alturaBuraco / 2.0f) - ALTURA_TAMPA, lt, ALTURA_TAMPA);
        return cv::Rect(xt, cvRound(centroBuraco + alturaBuraco / 2.0f), lt, ALTURA_TAMPA);
    }

    static void desenharDegrade(cv::Mat& tela, const cv::Rect& r) {
        for (int i = 0; i < r.width; ++i) {
            int coluna = r.x + i;
            if (coluna < 0 || coluna >= tela.cols) continue;
            double t = static_cast<double>(i) / std::max(1, r.width - 1);
            double luz = 1.0 - std::abs(t - 0.32) / 0.68;
            cv::Scalar cor = Desenho::misturarCores(Tema::ROSA_FORTE, Tema::ROSA_CLARO, luz);
            cv::line(tela, { coluna, std::max(0, r.y) },
                     { coluna, std::min(tela.rows - 1, r.y + r.height - 1) }, cor, 1);
        }
    }

    void desenharCorpo(cv::Mat& tela, const cv::Rect& r) const {
        if (r.height <= 0) return;
        desenharDegrade(tela, r);
        cv::rectangle(tela, r, Tema::AMEIXA, 3, cv::LINE_AA);
        // bolinhas
        for (int y = r.y + 30; y < r.y + r.height - 20; y += 55) {
            int cx = r.x + ((y / 55) % 2 == 0 ? largura / 3 : 2 * largura / 3);
            cv::circle(tela, { cx, y }, 5, Tema::ROSA_BEBE, cv::FILLED, cv::LINE_AA);
        }
        // reflexo branco
        cv::line(tela, { r.x + largura / 5, std::max(0, r.y) },
                 { r.x + largura / 5, r.y + r.height }, Tema::BRANCO, 4, cv::LINE_AA);
    }

    void desenharTampa(cv::Mat& tela, const cv::Rect& r) const {
        desenharDegrade(tela, r);
        Desenho::contornoArredondado(tela, r, Tema::AMEIXA, 8, 3);
        cv::Point2f meio(r.x + r.width / 2.0f, r.y + r.height / 2.0f + 1);
        Desenho::coracao(tela, meio, 22, Tema::BRANCO);
        Desenho::coracao(tela, meio, 15, Tema::ROSA_FORTE);
    }

    // acha o ponto do retangulo mais perto do centro do circulo e ve se ta dentro do raio
    static bool circuloBateNoRetangulo(cv::Point2f c, float raio, const cv::Rect& r) {
        if (r.width <= 0 || r.height <= 0) return false;
        float px = std::clamp(c.x, static_cast<float>(r.x), static_cast<float>(r.x + r.width));
        float py = std::clamp(c.y, static_cast<float>(r.y), static_cast<float>(r.y + r.height));
        float dx = c.x - px, dy = c.y - py;
        return dx * dx + dy * dy < raio * raio;
    }

    static constexpr int EXTRA_TAMPA  = 16;
    static constexpr int ALTURA_TAMPA = 34;

    float x, centroBuraco, alturaBuraco;
    int largura, alturaTela;
    bool pontuou = false;
};
