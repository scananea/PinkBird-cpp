#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "Tema.h"


class Desenho {
public: 
    static void colarImagem(cv::Mat& fundo, const cv::Mat& img, cv::Point centro) {
        if (img.empty() || img.channels() != 4 || fundo.channels() != 3) return;

        cv::Rect areaImg(centro.x - img.cols / 2, centro.y - img.rows / 2, img.cols, img.rows);
        cv::Rect area = areaImg & cv::Rect(0, 0, fundo.cols, fundo.rows);  
        if (area.empty()) return;

        int desvioX = area.x - areaImg.x;
        int desvioY = area.y - areaImg.y;

        for (int y = 0; y < area.height; ++y) {
            const cv::Vec4b* linhaImg = img.ptr<cv::Vec4b>(desvioY + y) + desvioX;
            cv::Vec3b* linhaFundo = fundo.ptr<cv::Vec3b>(area.y + y) + area.x;
            for (int x = 0; x < area.width; ++x) {
                int alfa = linhaImg[x][3];
                if (alfa == 0) continue; 
                for (int c = 0; c < 3; ++c)
                    linhaFundo[x][c] = static_cast<uchar>((linhaImg[x][c] * alfa + linhaFundo[x][c] * (255 - alfa)) / 255);
            }
        }
    }

    static cv::Mat redimensionar(const cv::Mat& img, int tamanho) {
        if (img.empty()) return img;
        cv::Mat saida;
        double escala = static_cast<double>(tamanho) / std::max(img.cols, img.rows);
        cv::resize(img, saida, cv::Size(), escala, escala, cv::INTER_AREA);
        return saida;
    }


    static cv::Mat girarImagem(const cv::Mat& img, double anguloGraus) {
        if (img.empty() || std::abs(anguloGraus) < 0.5) return img;

        
        double cx = img.cols / 2.0, cy = img.rows / 2.0;
        double rad = anguloGraus * CV_PI / 180.0;
        double a = std::cos(rad), b = std::sin(rad);
        cv::Matx23d matriz(a, b, (1 - a) * cx - b * cy,
                           -b, a, b * cx + (1 - a) * cy);

        cv::Mat saida;
        cv::warpAffine(img, saida, matriz, img.size(), cv::INTER_LINEAR,
                       cv::BORDER_CONSTANT, cv::Scalar(0, 0, 0, 0));
        return saida;
    }

   
    static void colorir(cv::Mat& img, const cv::Scalar& cor, double intensidade) {
        cv::Mat camada(img.size(), img.type(), cor);
        cv::addWeighted(img, 1.0 - intensidade, camada, intensidade, 0, img);
    }

    static void retanguloArredondado(cv::Mat& img, cv::Rect r, const cv::Scalar& cor, int raio) {
        raio = std::max(1, std::min(raio, std::min(r.width, r.height) / 2));
        cv::rectangle(img, cv::Rect(r.x + raio, r.y, r.width - 2 * raio, r.height), cor, cv::FILLED, cv::LINE_AA);
        cv::rectangle(img, cv::Rect(r.x, r.y + raio, r.width, r.height - 2 * raio), cor, cv::FILLED, cv::LINE_AA);
        cv::circle(img, { r.x + raio,               r.y + raio },                raio, cor, cv::FILLED, cv::LINE_AA);
        cv::circle(img, { r.x + r.width - raio - 1, r.y + raio },                raio, cor, cv::FILLED, cv::LINE_AA);
        cv::circle(img, { r.x + raio,               r.y + r.height - raio - 1 }, raio, cor, cv::FILLED, cv::LINE_AA);
        cv::circle(img, { r.x + r.width - raio - 1, r.y + r.height - raio - 1 }, raio, cor, cv::FILLED, cv::LINE_AA);
    }

    static void contornoArredondado(cv::Mat& img, cv::Rect r, const cv::Scalar& cor, int raio, int espessura) {
        raio = std::max(1, std::min(raio, std::min(r.width, r.height) / 2));
        int x1 = r.x, y1 = r.y, x2 = r.x + r.width - 1, y2 = r.y + r.height - 1;
        cv::line(img, { x1 + raio, y1 }, { x2 - raio, y1 }, cor, espessura, cv::LINE_AA);
        cv::line(img, { x1 + raio, y2 }, { x2 - raio, y2 }, cor, espessura, cv::LINE_AA);
        cv::line(img, { x1, y1 + raio }, { x1, y2 - raio }, cor, espessura, cv::LINE_AA);
        cv::line(img, { x2, y1 + raio }, { x2, y2 - raio }, cor, espessura, cv::LINE_AA);
        cv::Size eixos(raio, raio);
        cv::ellipse(img, { x1 + raio, y1 + raio }, eixos, 180, 0, 90, cor, espessura, cv::LINE_AA);
        cv::ellipse(img, { x2 - raio, y1 + raio }, eixos, 270, 0, 90, cor, espessura, cv::LINE_AA);
        cv::ellipse(img, { x2 - raio, y2 - raio }, eixos,   0, 0, 90, cor, espessura, cv::LINE_AA);
        cv::ellipse(img, { x1 + raio, y2 - raio }, eixos,  90, 0, 90, cor, espessura, cv::LINE_AA);
    }

 
    static void painel(cv::Mat& img, cv::Rect r, const cv::Scalar& corFundo, double opacidade,
                       const cv::Scalar& corBorda, int raio = 24, int espessuraBorda = 3) {
        cv::Rect visivel = r & cv::Rect(0, 0, img.cols, img.rows);
        if (visivel.empty()) return;
        cv::Mat pedaco = img(visivel);
        cv::Mat camada = pedaco.clone();
        cv::Rect local(r.x - visivel.x, r.y - visivel.y, r.width, r.height);
        retanguloArredondado(camada, local, corFundo, raio);
        cv::addWeighted(camada, opacidade, pedaco, 1.0 - opacidade, 0, pedaco);
        if (espessuraBorda > 0) contornoArredondado(img, r, corBorda, raio, espessuraBorda);
    }

 
    static void texto(cv::Mat& img, const std::string& txt, cv::Point pos, int fonte, double escala,
                      const cv::Scalar& cor, const cv::Scalar& corContorno, int espessura = 2) {
        cv::putText(img, txt, pos, fonte, escala, corContorno, espessura + 6, cv::LINE_AA);
        cv::putText(img, txt, pos, fonte, escala, cor, espessura, cv::LINE_AA);
    }

    static void textoCentralizado(cv::Mat& img, const std::string& txt, int centroX, int y, int fonte,
                                  double escala, const cv::Scalar& cor, const cv::Scalar& corContorno,
                                  int espessura = 2) {
        int largura = larguraTexto(txt, fonte, escala, espessura);
        texto(img, txt, { centroX - largura / 2, y }, fonte, escala, cor, corContorno, espessura);
    }

    static int larguraTexto(const std::string& txt, int fonte, double escala, int espessura) {
        int base = 0;
        return cv::getTextSize(txt, fonte, escala, espessura, &base).width;
    }

    static void coracao(cv::Mat& img, cv::Point2f centro, float tamanho, const cv::Scalar& cor) {
        std::vector<cv::Point> pontos;
        for (int i = 0; i < 40; ++i) {
            double t = 2.0 * CV_PI * i / 40.0;
            double x = 16 * std::pow(std::sin(t), 3);
            double y = 13 * std::cos(t) - 5 * std::cos(2 * t) - 2 * std::cos(3 * t) - std::cos(4 * t);
            pontos.emplace_back(cvRound(centro.x + x * tamanho / 32.0), cvRound(centro.y - y * tamanho / 32.0));
        }
        cv::fillPoly(img, std::vector<std::vector<cv::Point>>{ pontos }, cor, cv::LINE_AA);
    }

    static void brilho(cv::Mat& img, cv::Point2f c, float tam, const cv::Scalar& cor) {
        if (tam < 1.0f) return;
        float k = tam * 0.22f;
        std::vector<cv::Point> pontos = {
            { cvRound(c.x),       cvRound(c.y - tam) }, { cvRound(c.x + k), cvRound(c.y - k) },
            { cvRound(c.x + tam), cvRound(c.y) },       { cvRound(c.x + k), cvRound(c.y + k) },
            { cvRound(c.x),       cvRound(c.y + tam) }, { cvRound(c.x - k), cvRound(c.y + k) },
            { cvRound(c.x - tam), cvRound(c.y) },       { cvRound(c.x - k), cvRound(c.y - k) } };
        cv::fillPoly(img, std::vector<std::vector<cv::Point>>{ pontos }, cor, cv::LINE_AA);
        cv::circle(img, c, std::max(1, cvRound(tam * 0.18f)), Tema::BRANCO, cv::FILLED, cv::LINE_AA);
    }

    // t = 0 da a cor a, t = 1 da a cor b
    static cv::Scalar misturarCores(const cv::Scalar& a, const cv::Scalar& b, double t) {
        t = std::clamp(t, 0.0, 1.0);
        return a * (1.0 - t) + b * t;
    }
};
