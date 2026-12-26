#include "lua/lua_multi_picker.hpp"

namespace nl::lua {

MultiPickerApi& MultiPickerApi::Instance() {
    static MultiPickerApi api;
    return api;
}

void MultiPickerApi::Register() {}
int MultiPickerApi::Create(const std::string& name, const std::vector<std::string>& items) { (void)name; (void)items; return 0; }
void MultiPickerApi::SetSelected(int id, const std::vector<int>& selected) { (void)id; (void)selected; }
std::vector<int> MultiPickerApi::GetSelected(int id) { (void)id; return {}; }
void MultiPickerApi::Destroy(int id) { (void)id; }

} // namespace nl::lua
