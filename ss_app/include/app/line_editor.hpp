#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace ss::app {

class LineEditor {
public:
    const std::string& text() const {
        return text_;
    }

    std::size_t caret() const {
        return caret_;
    }

    void set_text(std::string text);
    void clear();

    void insert(std::string_view text);
    void backspace();
    void erase_forward();
    void move_left();
    void move_right();
    void move_home();
    void move_end();

    bool handle_key(std::string_view key);

private:
    std::size_t previous_char() const;
    std::size_t next_char() const;

    std::string text_;
    std::size_t caret_ = 0;
};

}
