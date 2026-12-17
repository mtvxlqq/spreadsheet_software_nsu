#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>

#include "core/function.hpp"

namespace ss::core {

class FunctionRegistry final : public FunctionProvider {
public:
    using Factory = std::function<std::shared_ptr<const Function>()>;

    void add(std::string name, Factory factory);

    std::shared_ptr<const Function> create(std::string_view name) const override;

private:
    std::map<std::string, Factory> factories_;
};

}
