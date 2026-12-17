#pragma once

#include <string_view>

namespace ss::app {

class Session;

class Mode {
public:
    virtual ~Mode() = default;
    Mode(const Mode&) = delete;
    Mode& operator=(const Mode&) = delete;
    Mode(Mode&&) = delete;
    Mode& operator=(Mode&&) = delete;

    virtual std::string_view name() const = 0;
    virtual void handle_key(Session& session, std::string_view key) const = 0;

    virtual bool edits_cell() const {
        return false;
    }

    virtual bool shows_help() const {
        return false;
    }

    virtual bool uses_command_line() const {
        return false;
    }

    virtual bool keeps_selection() const {
        return false;
    }

protected:
    Mode() = default;
};

}
