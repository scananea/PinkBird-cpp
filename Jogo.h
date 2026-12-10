#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include "Cano.h"
#include "DetectorRosto.h"
#include "Desenho.h"
#include "EfeitoGlitter.h"
#include "EstadoJogo.h"
#include "GerenciadorCanos.h"
#include "GerenciadorRecorde.h"
#include "GerenciadorSom.h"
#include "Menu.h"
#include "Passaro.h"
#include "Placar.h"
#include "Recursos.h"
#include "Tema.h"

class Jogo {
public:
    Jogo()
        : passaro(110),
          canos(Tema::LARGURA, Tema::ALTURA),
          recordes(Recursos::caminho("recorde.txt")),
          placar(recordes),
          glitter(Tema::LARGURA, Tema::ALTURA),
          menu(Tema::LARGURA, Tema::ALTURA) {}

    bool iniciar(int numeroCamera = 0) {
        if (!rosto.carregar(Recursos::caminho("face_detection_yunet_2023mar.onnx"))) {
            std::cerr << "Baixe o face_detection_yunet_2023mar.onnx e coloque na pasta recursos.\n";
            return false;
        }

        camera.open(numeroCamera);
        if (!camera.isOpened()) {
            std::cerr << "[Erro] Nao consegui abrir a camera " << numeroCamera << "\n";
            return false;
        }
        camera.set(cv::CAP_PROP_FRAME_WIDTH, 640);
        camera.set(cv::CAP_PROP_FRAME_HEIGHT, 480);

        passaro.carregarImagem(Recursos::caminho("passaro.png"));
        placar.definirIcones(cv::imread(Recursos::caminho("coracao.png"), cv::IMREAD_UNCHANGED),
                             cv::imread(Recursos::caminho("coroa.png"), cv::IMREAD_UNCHANGED));

        som.carregarSom("ponto",   Recursos::caminho("ponto.wav"));
        som.carregarSom("batida",  Recursos::caminho("batida.wav"));
        som.carregarSom("recorde", Recursos::caminho("recorde.wav"));
        som.carregarSom("inicio",  Recursos::caminho("inicio.wav"));

        cv::namedWindow(NOME_JANELA, cv::WINDOW_AUTOSIZE);
        mostrarMenuConsole();
        irParaMenu();
        return true;
    }

    void executar() {
        using Relogio = std::chrono::steady_clock;
        auto ultimo = Relogio::now();
        bool janelaJaApareceu = false;

        while (rodando) {
            cv::Mat quadro;
            if (!lerQuadro(quadro)) {
                std::cerr << "[Erro] A camera parou de mandar imagem.\n";
                break;
            }

            auto agora = Relogio::now();
            double dt = std::min(0.05, std::chrono::duration<double>(agora - ultimo).count());
            ultimo = agora;
            tempo += dt;

            rosto.processar(quadro);
            atualizar(dt);
            desenhar(quadro);
            cv::imshow(NOME_JANELA, quadro);

            int tecla = cv::waitKey(1);
            if (tecla != -1) tratarTecla(tecla & 0xFF);

           //x da janela tb sai
            double visivel = cv::getWindowProperty(NOME_JANELA, cv::WND_PROP_VISIBLE);
            if (visivel >= 1) janelaJaApareceu = true;
            else if (janelaJaApareceu) rodando = false;
        }

        placar.finalizarPartida();
        recordes.salvar();
        camera.release();
        cv::destroyAllWindows();
        std::cout << "Tchau! Seu recorde e " << recordes.getRecorde() << " <3\n";
    }

private:
    bool lerQuadro(cv::Mat& saida) {
        cv::Mat bruto;
        if (!camera.read(bruto) || bruto.empty()) return false;
        if (espelhar) cv::flip(bruto, bruto, 1);  // modo espelho
        cv::resize(bruto, saida, cv::Size(Tema::LARGURA, Tema::ALTURA));
        return true;
    }

    void tratarTecla(int tecla) {
        if (tecla == 27 || tecla == 'q' || tecla == 'Q') { rodando = false; return; } //27=esc
        if (tecla == 's' || tecla == 'S') som.alternar();
        if (tecla == 'e' || tecla == 'E') espelhar = !espelhar;
        if (tecla == 'd' || tecla == 'D') depurar = !depurar;

        bool espaco = (tecla == ' ' || tecla == 13);  // 13=enter
        bool teclaM = (tecla == 'm' || tecla == 'M');
        bool teclaP = (tecla == 'p' || tecla == 'P');

        switch (estado) {
            case EstadoJogo::MENU:
                if (espaco) comecarContagem();
                if (tecla == 'r' || tecla == 'R') { recordes.zerar(); placar.reiniciar(); }
                break;
            case EstadoJogo::JOGANDO:
                if (teclaP) estado = EstadoJogo::PAUSADO;
                if (teclaM) irParaMenu();
                break;
            case EstadoJogo::PAUSADO:
                if (teclaP || espaco) estado = EstadoJogo::JOGANDO;
                if (teclaM) irParaMenu();
                break;
            case EstadoJogo::FIM_DE_JOGO:
                if (espaco && tempoNoEstado > 0.7) comecarContagem(); 
                if (teclaM) irParaMenu();
                break;
            default: break;
        }
    }

    void mudarEstado(EstadoJogo novo) {
        estado = novo;
        tempoNoEstado = 0.0;
    }

    void irParaMenu() {
        mudarEstado(EstadoJogo::MENU);
        canos.reiniciar();
        glitter.definirQuantidadeAmbiente(14);
    }

    void comecarContagem() {
        mudarEstado(EstadoJogo::CONTAGEM);
        canos.reiniciar();
        placar.reiniciar();
        glitter.limpar();
        glitter.definirQuantidadeAmbiente(6);
        cv::Point2f inicio = rosto.temRosto() ? rosto.getNariz()
                                              : cv::Point2f(Tema::LARGURA * 0.3f, Tema::ALTURA * 0.5f);
        passaro.reiniciar(inicio);
        som.tocar("inicio");
    }

    void terminarPartida() {
        mudarEstado(EstadoJogo::FIM_DE_JOGO);
        som.tocar("batida");
        glitter.explosao(passaro.getPosicao(), 60);
        glitter.definirQuantidadeAmbiente(14);
        placar.finalizarPartida();
    }

    void atualizar(double dt) {
        tempoNoEstado += dt;
        glitter.atualizar(dt);

        switch (estado) {
            case EstadoJogo::MENU:
                if (rosto.temRosto()) passaro.definirAlvo(rosto.getNariz());
                else passaro.flutuar({ Tema::LARGURA / 2.0f, 285.0f }, tempo);
                passaro.atualizar(dt);
                break;
            case EstadoJogo::CONTAGEM:
                if (rosto.temRosto()) passaro.definirAlvo(rosto.getNariz());
                passaro.atualizar(dt);
                if (tempoNoEstado >= SEGUNDOS_CONTAGEM) mudarEstado(EstadoJogo::JOGANDO);
                break;
            case EstadoJogo::JOGANDO:
                atualizarJogando(dt);
                break;
            default: break;
        }
    }

    void atualizarJogando(double dt) {
        if (!rosto.temRosto()) return; 

        passaro.definirAlvo(rosto.getNariz());
        passaro.atualizar(dt);
        canos.atualizar(dt, placar.getPontos());
        glitter.rastro(passaro.getPosicao(), dt);

        int passou = canos.contarUltrapassados(passaro.getPosicao().x);
        for (int i = 0; i < passou; ++i) {
            bool novoRecorde = placar.somarPonto();
            glitter.explosao(passaro.getPosicao(), novoRecorde ? 70 : 25);
            som.tocar(novoRecorde ? "recorde" : "ponto");
        }

        if (canos.verificarColisao(passaro.getPosicao(), passaro.getRaio())) terminarPartida();
    }

    void desenhar(cv::Mat& tela) {
        Desenho::colorir(tela, Tema::ROSA_BEBE, estado == EstadoJogo::MENU ? 0.45 : 0.28);

        switch (estado) {
            case EstadoJogo::MENU:
                glitter.desenhar(tela);
                menu.desenharPrincipal(tela, som.estaLigado(), espelhar, tempo);
                passaro.desenhar(tela);
                desenharRecordeMenu(tela);
                break;

            case EstadoJogo::CONTAGEM:
                glitter.desenhar(tela);
                passaro.desenhar(tela);
                placar.desenhar(tela, tempo);
                menu.desenharContagem(tela, static_cast<int>(std::ceil(SEGUNDOS_CONTAGEM - tempoNoEstado)));
                break;

            case EstadoJogo::JOGANDO:
            case EstadoJogo::PAUSADO:
                canos.desenhar(tela);
                glitter.desenhar(tela);
                passaro.desenhar(tela);
                placar.desenhar(tela, tempo);
                desenharNivel(tela);
                if (estado == EstadoJogo::JOGANDO && tempoNoEstado < 0.8) menu.desenharVoa(tela);
                if (estado == EstadoJogo::PAUSADO) menu.desenharPausa(tela);
                else if (!rosto.temRosto()) menu.desenharRostoPerdido(tela, tempo);
                break;

            case EstadoJogo::FIM_DE_JOGO:
                canos.desenhar(tela);
                passaro.desenhar(tela);
                glitter.desenhar(tela);
                menu.desenharFimDeJogo(tela, placar.getPontos(), placar.getRecorde(),
                                       placar.bateuRecorde(), tempo);
                break;
        }

        if (depurar) rosto.desenharDepuracao(tela);
        rosto.desenharStatus(tela);
    }

    void desenharRecordeMenu(cv::Mat& tela) const {
        std::string txt = "Recorde: " + std::to_string(recordes.getRecorde());
        Desenho::textoCentralizado(tela, txt, Tema::LARGURA / 2, 360, Tema::FONTE_TEXTO, 0.9,
                                   Tema::ROSA_FORTE, Tema::BRANCO, 2);
    }

    void desenharNivel(cv::Mat& tela) const {
        std::string txt = "nivel " + std::to_string(canos.getNivel());
        Desenho::texto(tela, txt, { Tema::LARGURA - 130, Tema::ALTURA - 25 }, Tema::FONTE_TEXTO, 0.7,
                       Tema::ROSA_FORTE, Tema::BRANCO, 2);
    }

    void mostrarMenuConsole() const {
        std::cout << "\n"
                  << "  *** FLAP BIRD ***\n"
                  << "  -----------------\n"
                  << "  ESPACO  jogar / jogar de novo\n"
                  << "  P       pausar\n"
                  << "  M       voltar ao menu\n"
                  << "  S       liga/desliga o som\n"
                  << "  E       liga/desliga o modo espelho\n"
                  << "  D       mostra a deteccao do rosto\n"
                  << "  R       zera o recorde (no menu)\n"
                  << "  ESC/Q   sair\n"
                  << "  Recorde atual: " << recordes.getRecorde() << "\n\n";
    }

    static constexpr double SEGUNDOS_CONTAGEM = 3.0;
    const std::string NOME_JANELA = "Flap Bird";

    cv::VideoCapture camera;
    DetectorRosto rosto;
    Passaro passaro;
    GerenciadorCanos canos;
    GerenciadorRecorde recordes;
    Placar placar;
    GerenciadorSom som;
    EfeitoGlitter glitter;
    Menu menu;

    EstadoJogo estado = EstadoJogo::MENU;
    double tempo = 0.0;
    double tempoNoEstado = 0.0;
    bool rodando = true;
    bool espelhar = true;
    bool depurar = false;
};
