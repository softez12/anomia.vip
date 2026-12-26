#include "lua/lua_font.hpp"

namespace nl::lua {

FontApi& FontApi::Instance() {
    static FontApi api;
    return api;
}

void FontApi::Register() {}
int FontApi::Create(const std::string& family, float size, int weight, bool italic) {
    (void)family; (void)size; (void)weight; (void)italic;
    return 0;
}
int FontApi::CreateFromFile(const std::string& path, float size) { (void)path; (void)size; return 0; }
void FontApi::Destroy(int handle) { (void)handle; }
float FontApi::MeasureWidth(int handle, const std::string& text) { (void)handle; (void)text; return 0.f; }

} // namespace nl::lua
