#pragma once
#include <cstdlib>
#include <map>
#include <string>

#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX  
    #endif
    #include <windows.h>
    #include <mmsystem.h>
    #ifdef _MSC_VER
        #pragma comment(lib, "winmm.lib")
    #endif
#endif

class GerenciadorSom {
public:
    void carregarSom(const std::string& nome, const std::string& caminho) { sons[nome] = caminho; }

    void tocar(const std::string& nome) const {
        if (!ligado) return;
        auto it = sons.find(nome);
        if (it == sons.end()) return;
        tocarArquivo(it->second);
    }

    void alternar() { ligado = !ligado; }
    bool estaLigado() const { return ligado; }

private:
    static void tocarArquivo(const std::string& caminho) {
#ifdef _WIN32
        PlaySoundA(caminho.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#elif defined(__APPLE__)
        std::string comando = "afplay \"" + caminho + "\" >/dev/null 2>&1 &";
        int r = std::system(comando.c_str()); (void)r;
#else
        std::string comando = "(aplay -q \"" + caminho + "\" || paplay \"" + caminho + "\") >/dev/null 2>&1 &";
        int r = std::system(comando.c_str()); (void)r;
#endif
    }

    std::map<std::string, std::string> sons;
    bool ligado = true;
};
