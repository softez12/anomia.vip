#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace nl::auth {

struct ProfileHeader {
    uint64_t magic = 0;
    uint32_t version = 0;
    uint32_t flags = 0;
    uint32_t blob_size = 0;
    uint32_t reserved = 0;
    char name[0x100]{};
    uint8_t blob[0x8000]{};
};

class Profile {
public:
    static Profile& Instance();
    uint32_t Update(const void* data);
    bool valid() const { return valid_; }
    const std::string& name() const { return name_; }
    const std::vector<uint8_t>& blob() const { return blob_; }
    uint32_t last_status() const { return last_status_; }

private:
    bool valid_ = false;
    std::string name_;
    std::vector<uint8_t> blob_;
    uint32_t last_status_ = 0;
};

} // namespace nl::auth
