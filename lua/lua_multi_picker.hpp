#pragma once
#include <string>
#include <vector>

namespace nl::lua {

class MultiPickerApi {
public:
    static MultiPickerApi& Instance();
    void Register();
    int Create(const std::string& name, const std::vector<std::string>& items);
    void SetSelected(int id, const std::vector<int>& selected);
    std::vector<int> GetSelected(int id);
    void Destroy(int id);
};

} // namespace nl::lua
