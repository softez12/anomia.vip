#pragma once

namespace nl::features {

class ChatFilter {
public:
    static ChatFilter& Instance();
    void Run();
    bool filter_chat() const { return filter_chat_; }
    bool filter_console() const { return filter_console_; }
    bool reveal_enemy_chat() const { return reveal_enemy_chat_; }
    bool disable_profanity_filter() const { return disable_profanity_filter_; }

private:
    bool filter_chat_ = false;
    bool filter_console_ = false;
    bool reveal_enemy_chat_ = false;
    bool disable_profanity_filter_ = false;
};

} // namespace nl::features
