#include "lua/lua_particle.hpp"

namespace nl::lua {

ParticleApi& ParticleApi::Instance() {
    static ParticleApi api;
    return api;
}

void ParticleApi::Register() {}
int ParticleApi::Create(const std::string& path, const Vec3& origin, const Vec3& angles) {
    (void)path; (void)origin; (void)angles;
    return 0;
}
void ParticleApi::Destroy(int handle) { (void)handle; }
void ParticleApi::SetControlPoint(int handle, int point, const Vec3& value) { (void)handle; (void)point; (void)value; }
void ParticleApi::SetControlPointEntity(int handle, int point, int entity) { (void)handle; (void)point; (void)entity; }

} // namespace nl::lua
