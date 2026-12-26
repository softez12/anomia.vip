#pragma once

namespace nl::features {

class Transparency {
public:
    static Transparency& Instance();
    void Run();
    bool wall() const { return wall_; }
    bool teammates() const { return teammates_; }
    bool scoped() const { return scoped_; }
    bool grenade() const { return grenade_; }
    float value() const { return value_; }

private:
    bool wall_ = false;
    bool teammates_ = false;
    bool scoped_ = false;
    bool grenade_ = false;
    float value_ = 0.f;
};

} // namespace nl::features
