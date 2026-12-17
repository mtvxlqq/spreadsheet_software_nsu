#pragma once

#include <filesystem>
#include <istream>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ss::app {

struct KeymapLoadResult;

bool is_text_key(std::string_view key);

class Keymap final {
public:
    Keymap() = default;

    static Keymap defaults();

    static KeymapLoadResult load(const std::filesystem::path& path,
                                 const std::vector<std::string>& known_actions);
    static KeymapLoadResult load(std::istream& in, const std::vector<std::string>& known_actions);

    static std::optional<std::string> normalize_key(std::string_view key);

    void bind(std::string_view key, std::string action);

    std::optional<std::string> action_for(std::string_view key) const;
    std::vector<std::string> keys_for(std::string_view action) const;

private:
    std::map<std::string, std::string> actions_;
};

struct KeymapLoadResult {
    Keymap keymap;
    std::vector<std::string> warnings;
};

}
