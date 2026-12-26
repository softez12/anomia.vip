#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::lua {

class ParticleApi {
public:
    static ParticleApi& Instance();
    void Register();
    int Create(const std::string& path, const Vec3& origin, const Vec3& angles);
    void Destroy(int handle);
    void SetControlPoint(int handle, int point, const Vec3& value);
    void SetControlPointEntity(int handle, int point, int entity);
};

} // namespace nl::lua
