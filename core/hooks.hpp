#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace nl {

class Hook {
public:
    Hook() = default;
    ~Hook();
    Hook(const Hook&) = delete;
    Hook& operator=(const Hook&) = delete;

    bool InstallInline(void* target, void* detour, const char* name = "");
    bool InstallVTable(void* object, size_t index, void* detour, const char* name = "");
    bool Remove();

    void* target() const { return target_; }
    void* original() const { return original_; }
    bool installed() const { return installed_; }
    const std::string& name() const { return name_; }

private:
    void* target_ = nullptr;
    void* original_ = nullptr;
    void** vtable_slot_ = nullptr;
    void* vtable_original_ = nullptr;
    bool installed_ = false;
    std::string name_;
};

class HookManager {
public:
    static HookManager& Instance();
    Hook* Add(std::unique_ptr<Hook> hook);
    void RemoveAll();
    const std::vector<std::unique_ptr<Hook>>& hooks() const { return hooks_; }

private:
    std::vector<std::unique_ptr<Hook>> hooks_;
};

} // namespace nl
