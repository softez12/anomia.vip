#include "auth/profile.hpp"
#include "core/log.hpp"
#include "version.hpp"
#include <cstring>

namespace nl::auth {

Profile& Profile::Instance() {
    static Profile profile;
    return profile;
}

uint32_t Profile::Update(const void* data) {
    // NLUpdateProfile ABI (export RVA 0x11c2000; body at 0x11c2006):
    //   [0x00] uint64 magic   == "NLUPD01"
    //   [0x08] uint32 version == 1
    //   [0x0c] uint32 flags   (bit0 name, bit1 blob, bit2 avatar)
    //   [0x10] uint32 blob_size (<= 0x8000 when bit1 set)
    //   [0x18] const void* blob
    //   [0x20] char name[0x100] (when bit0 set)
    // Returns 0 on success, 0x57 on invalid input, 0xaa when busy.
    if (!data) {
        last_status_ = nl::version::kProfileDisabled;
        return last_status_;
    }
    const auto* bytes = static_cast<const uint8_t*>(data);
    uint64_t magic = 0;
    std::memcpy(&magic, bytes, sizeof(magic));
    if (magic != nl::version::kProfileMagic) {
        last_status_ = nl::version::kProfileDisabled;
        return last_status_;
    }
    uint32_t version = 0;
    uint32_t flags = 0;
    uint32_t blob_size = 0;
    std::memcpy(&version, bytes + 8, sizeof(version));
    std::memcpy(&flags, bytes + 0x0c, sizeof(flags));
    std::memcpy(&blob_size, bytes + 0x10, sizeof(blob_size));
    if (version != nl::version::kProfileVersion || blob_size == 0 || blob_size > nl::version::kProfileMaxBlob) {
        last_status_ = nl::version::kProfileDisabled;
        return last_status_;
    }
    if (flags & 1) {
        name_.assign(reinterpret_cast<const char*>(bytes + 0x20), strnlen(reinterpret_cast<const char*>(bytes + 0x20), 0x100));
    }
    if (flags & 2) {
        blob_.assign(bytes + 0x18, bytes + 0x18 + blob_size);
    }
    valid_ = true;
    last_status_ = 0;
    Log::Info("profile", "profile updated | name %s | %u bytes", name_.c_str(), blob_size);
    return 0;
}

} // namespace nl::auth
