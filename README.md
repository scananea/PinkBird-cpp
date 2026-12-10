# PinkBird

Jogo no estilo "flappy" em C++ com OpenCV, controlado pelo **rosto**: a webcam detecta o seu rosto e o passarinho segue a posição do seu **nariz**. Desvie dos canos para fazer pontos!

![Diagrama UML](docs/UML.png)

## Como jogar

1. Abra o jogo com a webcam conectada.
2. No menu, aperte **ESPAÇO** para começar.
3. Durante a contagem regressiva, posicione o nariz no passarinho.
4. Mexa a cabeça para guiar o passarinho entre os canos. Cada cano ultrapassado vale 1 ponto.
5. O jogo fica mais rápido conforme o nível sobe. Se bater em um cano, a partida acaba.

Se o rosto sair da frente da câmera, o jogo espera você voltar.

### Controles

| Tecla       | Ação                                    |
|-------------|-----------------------------------------|
| ESPAÇO      | Jogar / jogar de novo                   |
| P           | Pausar / continuar                      |
| M           | Voltar ao menu                          |
| S           | Ligar/desligar o som                    |
| E           | Ligar/desligar o modo espelho           |
| D           | Mostrar a detecção do rosto (depuração) |
| R           | Zerar o recorde (no menu)               |
| ESC ou Q    | Sair                                    |

## Requisitos

- **Windows** (o som usa a biblioteca `winmm` do Windows)
- **Webcam**
- **CMake** 3.10 ou mais novo
- **Compilador C++17** (testado com MinGW-w64 do MSYS2)
- **OpenCV 5** com o módulo `objdetect` (usa o detector de rosto `FaceDetectorYN`)

### Instalando o OpenCV pelo MSYS2

No terminal **MSYS2 MinGW64**:

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-opencv
```

> O `CMakeLists.txt` procura o OpenCV em `C:/msys64/mingw64/lib/cmake/opencv5`.
> Se o seu OpenCV estiver em outro lugar, ajuste a linha `set(OpenCV_DIR ...)` no `CMakeLists.txt`.

## Como compilar

Na pasta do projeto:

```bash
mkdir build
cd build
cmake .. -G Ninja
cmake --build .
```

## Como executar

Ainda dentro da pasta `build`:

```bash
./FlapBird.exe
```

Para usar outra câmera (por exemplo, a câmera 1):

```bash
./FlapBird.exe 1
```

O jogo procura a pasta `recursos/` automaticamente nas pastas acima de onde ele foi executado, então dá para rodar de dentro da `build/`.

## Estrutura do projeto

```
PinkBird/
├── CMakeLists.txt         configuração de compilação
├── main.cpp               ponto de entrada (cria e executa o Jogo)
├── Jogo.h                 laço principal e máquina de estados do jogo
├── EstadoJogo.h           estados: menu, contagem, jogando, pausado, fim de jogo
├── Passaro.h              passarinho que segue o nariz do jogador
├── Cano.h                 um par de canos (obstáculo)
├── GerenciadorCanos.h     cria, move os canos e controla o nível
├── DetectorRosto.h        detecção do rosto e do nariz com a YuNet (OpenCV)
├── Placar.h               pontuação e recorde exibidos na tela
├── GerenciadorRecorde.h   salva e carrega o recorde em arquivo
├── GerenciadorSom.h       toca os efeitos sonoros
├── Menu.h                 telas de menu, pausa e fim de jogo
├── EfeitoGlitter.h        partículas de brilho
├── Desenho.h              funções auxiliares de desenho
├── Tema.h                 cores, fontes e tamanho da tela
├── Recursos.h             localiza a pasta de recursos
├── docs/
│   └── UML.png            diagrama de classes
└── recursos/
    ├── face_detection_yunet_2023mar.onnx   modelo de detecção de rosto
    ├── passaro.png, coracao.png, coroa.png imagens
    ├── *.wav                               efeitos sonoros
    └── recorde.txt                         recorde salvo
```

## Créditos

- Detecção de rosto: modelo **YuNet** (`face_detection_yunet_2023mar.onnx`) do [OpenCV Zoo](https://github.com/opencv/opencv_zoo).
//obs, readme feito com a ajuda da IA (ClaudeCode)
