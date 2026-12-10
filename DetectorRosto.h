#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <iostream>
#include <string>
#include "Desenho.h"
#include "Tema.h"


class DetectorRosto {
public:
    bool carregar(const std::string& caminhoModelo) {
        try {
            detector = cv::FaceDetectorYN::create(caminhoModelo, "", cv::Size(320, 240),
                                                  CONFIANCA_MINIMA, 0.3f, 5000);
        } catch (const cv::Exception& e) {
            std::cerr << "[Erro] Nao deu pra carregar o modelo " << caminhoModelo << "\n" << e.what() << "\n";
            return false;
        }
        return !detector.empty();
    }

   
    bool processar(const cv::Mat& quadro) {
        // diminui a imagem p achar o rosto + rapido
        cv::Mat menor;
        cv::resize(quadro, menor, cv::Size(), ESCALA_DETECCAO, ESCALA_DETECCAO, cv::INTER_LINEAR);
        detector->setInputSize(menor.size());

        cv::Mat rostos;
        detector->detect(menor, rostos);

        if (rostos.empty() || rostos.rows == 0) {
            ++quadrosSemRosto;
            return false;
        }

        const float* r = rostos.ptr<float>(maiorRosto(rostos));
        float volta = static_cast<float>(1.0 / ESCALA_DETECCAO); 

        rosto = cv::Rect(cvRound(r[0] * volta), cvRound(r[1] * volta),
                         cvRound(r[2] * volta), cvRound(r[3] * volta));
        cv::Point2f narizAgora(r[8] * volta, r[9] * volta);

        if (quadrosSemRosto > TOLERANCIA || !jaAchouAlgumaVez) nariz = narizAgora;
        else nariz = nariz * (1.0f - SUAVIZACAO) + narizAgora * SUAVIZACAO;

        jaAchouAlgumaVez = true;
        quadrosSemRosto = 0;
        return true;
    }

    bool temRosto() const { return jaAchouAlgumaVez && quadrosSemRosto <= TOLERANCIA; }
    bool estaCarregado() const { return !detector.empty(); }
    cv::Point2f getNariz() const { return nariz; }
    cv::Rect getRosto() const { return rosto; }

    void desenharDepuracao(cv::Mat& tela) const {
        if (!temRosto()) return;
        Desenho::contornoArredondado(tela, rosto, Tema::LILAS, 20, 2);
        cv::circle(tela, nariz, 6, Tema::ROSA_FORTE, cv::FILLED, cv::LINE_AA);
    }

    //aviso se achou o rosto ja
    void desenharStatus(cv::Mat& tela) const {
        bool achou = temRosto();
        std::string txt = achou ? "rostinho detectado <3" : "procurando seu rostinho...";
        int largura = Desenho::larguraTexto(txt, Tema::FONTE_TEXTO, 0.6, 1) + 50;
        cv::Rect r(16, tela.rows - 52, largura, 38);
        cv::Scalar cor = achou ? Tema::ROSA_CHOQUE : Tema::LILAS;
        Desenho::painel(tela, r, Tema::ROSA_BEBE, 0.8, cor, 19, 2);
        cv::circle(tela, { r.x + 20, r.y + 19 }, 7, achou ? Tema::ROSA_FORTE : Tema::LILAS, cv::FILLED, cv::LINE_AA);
        cv::putText(tela, txt, { r.x + 36, r.y + 26 }, Tema::FONTE_TEXTO, 0.6, Tema::AMEIXA, 1, cv::LINE_AA);
    }

private:
    //+de uma pessoa = qm ta + perto
    static int maiorRosto(const cv::Mat& rostos) {
        int melhor = 0;
        float maiorArea = 0.0f;
        for (int i = 0; i < rostos.rows; ++i) {
            float area = rostos.at<float>(i, 2) * rostos.at<float>(i, 3);
            if (area > maiorArea) { maiorArea = area; melhor = i; }
        }
        return melhor;
    }

    static constexpr double ESCALA_DETECCAO  = 0.5;
    static constexpr float  CONFIANCA_MINIMA = 0.7f;
    static constexpr float  SUAVIZACAO       = 0.6f;
    static constexpr int    TOLERANCIA       = 8;  

    cv::Ptr<cv::FaceDetectorYN> detector;
    cv::Rect rosto;
    cv::Point2f nariz{ Tema::LARGURA / 2.0f, Tema::ALTURA / 2.0f };
    bool jaAchouAlgumaVez = false;
    int quadrosSemRosto = 1000;
};
