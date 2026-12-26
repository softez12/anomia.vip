#pragma once
#include <string>

namespace nl::lua {

class FontApi {
public:
    static FontApi& Instance();
    void Register();
    int Create(const std::string& family, float size, int weight = 400, bool italic = false);
    int CreateFromFile(const std::string& path, float size);
    void Destroy(int handle);
    float MeasureWidth(int handle, const std::string& text);
};

} // namespace nl::lua
