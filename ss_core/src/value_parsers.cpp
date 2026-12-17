#include "core/value_parser.hpp"

#include <charconv>
#include <cmath>
#include <optional>
#include <system_error>
#include <utility>

#include "core/date.hpp"

namespace ss::core {

namespace {

class NumberParser final : public ValueParser {
public:
    ValuePtr parse(std::string_view text) const override {
        double value = 0;
        const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
        if (error != std::errc{} || end != text.data() + text.size() || !std::isfinite(value)) {
            return nullptr;
        }
        return make_number(value);
    }
};

class DateParser final : public ValueParser {
public:
    ValuePtr parse(std::string_view text) const override {
        const std::optional<Date> date = parse_date(text);
        return date ? make_date(*date) : nullptr;
    }
};

}

void ValueParserRegistry::add(std::shared_ptr<const ValueParser> parser) {
    parsers_.push_back(std::move(parser));
}

ValuePtr ValueParserRegistry::parse(std::string_view text) const {
    for (const std::shared_ptr<const ValueParser>& parser : parsers_) {
        if (ValuePtr value = parser->parse(text)) {
            return value;
        }
    }
    return nullptr;
}

void register_value_parsers(ValueParserRegistry& registry) {
    registry.add(std::make_shared<const NumberParser>());
    registry.add(std::make_shared<const DateParser>());
}

}
