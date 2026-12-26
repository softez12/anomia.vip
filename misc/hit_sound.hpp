#pragma once

namespace nl::features {

class HitSound {
public:
    static HitSound& Instance();
    void Run();
    bool enabled() const { return enabled_; }
    int sound_id() const { return sound_id_; }
    float volume() const { return volume_; }

private:
    bool enabled_ = false;
    int sound_id_ = 0;
    float volume_ = 1.f;
};

} // namespace nl::features
