#pragma once
#include <filesystem>
#include <iostream>
#include <string>

class Recursos {
public:
    static std::string caminho(const std::string& nomeArquivo) {
        return pasta() + "/" + nomeArquivo;
    }

    static const std::string& pasta() {
        static const std::string p = encontrarPasta();
        return p;
    }

    static bool existe(const std::string& nomeArquivo) {
        return std::filesystem::exists(caminho(nomeArquivo));
    }

private:
    static std::string encontrarPasta() {
        namespace fs = std::filesystem;
        const char* opcoes[] = { "recursos", "../recursos", "../../recursos", "../../../recursos" };

        for (const char* p : opcoes)
            if (fs::exists(fs::path(p) / "passaro.png") ||
                fs::exists(fs::path(p) / "face_detection_yunet_2023mar.onnx"))
                return p;

        for (const char* p : opcoes)
            if (fs::is_directory(p)) return p;

        std::cerr << "[Aviso] Nao achei a pasta 'recursos', vou criar uma vazia.\n";
        fs::create_directories("recursos");
        return "recursos";
    }
};
