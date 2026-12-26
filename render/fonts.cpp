#include "render/fonts.hpp"
#include "core/log.hpp"

namespace nl::render {

Fonts& Fonts::Instance() {
    static Fonts fonts;
    return fonts;
}

bool Fonts::Init() {
    // Fonts observed in the binary: Stratum2 Mono Bold, verdana, verdanab, tahoma,
    // tahomabd, arial, arialbd, segoeui, leelawui, malgun, Nirmala, seguisym, ProggyClean.
    Load("default", "Stratum2Mono-Bold", 16.f);
    Load("verdana", "verdana.ttf", 16.f);
    Load("tahoma", "tahoma.ttf", 16.f);
    Load("arial", "arial.ttf", 16.f);
    Load("segoeui", "segoeui.ttf", 16.f);
    return true;
}

void Fonts::Shutdown() {
    faces_.clear();
}

void* Fonts::Load(const char* name, const char* file, float size) {
    FontFace face;
    face.name = name ? name : "";
    face.file = file ? file : "";
    face.size = size;
    faces_.push_back(face);
    return nullptr;
}

void* Fonts::Get(const char* name) {
    for (const auto& face : faces_) {
        if (face.name == (name ? name : "")) return face.handle;
    }
    return nullptr;
}

} // namespace nl::render
