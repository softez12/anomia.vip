#pragma once
#include <string>
#include <vector>

namespace nl::auth {

struct Component {
    std::string name;
    std::string path;
    bool loaded = false;
};

class Loader {
public:
    static Loader& Instance();
    bool Init();
    bool LoadComponent(const std::string& name);
    bool UnloadComponent(const std::string& name);
    const std::vector<Component>& components() const { return components_; }
    const std::string& directory() const { return directory_; }

private:
    std::vector<Component> components_;
    std::string directory_;
};

} // namespace nl::auth
