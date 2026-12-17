#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "core/number_format.hpp"

namespace ss::core {

class NumberFormatRegistry final {
public:
    using Factory = std::function<std::shared_ptr<const NumberFormat>(int digits)>;

    static constexpr int max_digits = 15;

    void add(std::string name, Factory factory);

    std::shared_ptr<const NumberFormat> create(std::string_view spec) const;

    std::string make_spec(std::string_view name, int digits) const;

    std::vector<std::string> names() const;

private:
    std::map<std::string, Factory, std::less<>> factories_;
    std::shared_ptr<const NumberFormat> general_ = std::make_shared<const GeneralFormat>();
};

void register_number_formats(NumberFormatRegistry& registry);

}
