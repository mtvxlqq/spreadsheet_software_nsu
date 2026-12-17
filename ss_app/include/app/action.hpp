#pragma once

#include <span>
#include <string>
#include <string_view>

namespace ss::app {

class Session;

class Action {
public:
    virtual ~Action() = default;
    Action(const Action&) = delete;
    Action& operator=(const Action&) = delete;
    Action(Action&&) = delete;
    Action& operator=(Action&&) = delete;

    virtual std::string_view name() const = 0;
    virtual std::string_view description() const = 0;
    virtual void execute(Session& session, std::span<const std::string> args) const = 0;

    virtual bool keeps_selection() const {
        return false;
    }

protected:
    Action() = default;
};

}
