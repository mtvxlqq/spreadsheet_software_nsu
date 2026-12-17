#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "app/action.hpp"

namespace ss::app {

class ActionRegistry final {
public:
    using Factory = std::function<std::unique_ptr<Action>()>;

    void add(std::string name, Factory factory);
    void add_alias(std::string alias, std::string_view name);

    std::unique_ptr<Action> create(std::string_view name) const;
    std::vector<std::string> names() const;

private:
    std::map<std::string, Factory, std::less<>> factories_;
    std::map<std::string, std::string, std::less<>> aliases_;
};

}
