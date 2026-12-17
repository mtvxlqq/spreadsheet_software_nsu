#pragma once

#include <memory>
#include <string_view>
#include <vector>

#include "core/value.hpp"

namespace ss::core {

class ValueParser {
public:
    virtual ~ValueParser() = default;
    ValueParser(const ValueParser&) = delete;
    ValueParser& operator=(const ValueParser&) = delete;
    ValueParser(ValueParser&&) = delete;
    ValueParser& operator=(ValueParser&&) = delete;

    virtual ValuePtr parse(std::string_view text) const = 0;

protected:
    ValueParser() = default;
};

class ValueParserRegistry final {
public:
    void add(std::shared_ptr<const ValueParser> parser);

    ValuePtr parse(std::string_view text) const;

private:
    std::vector<std::shared_ptr<const ValueParser>> parsers_;
};

void register_value_parsers(ValueParserRegistry& registry);

}
