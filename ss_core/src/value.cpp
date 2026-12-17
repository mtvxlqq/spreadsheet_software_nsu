#include "core/value.hpp"

#include <cmath>

#include "core/number_format.hpp"
#include "core/text.hpp"

namespace ss::core {

namespace {

std::partial_ordering compare_ignore_case(std::string_view lhs, std::string_view rhs) {
    return to_lower_ascii(lhs) <=> to_lower_ascii(rhs);
}

}

std::string_view error_text(ErrorCode code) {
    switch (code) {
        case ErrorCode::Div0:
            return "#DIV/0!";
        case ErrorCode::Ref:
            return "#REF!";
        case ErrorCode::Name:
            return "#NAME?";
        case ErrorCode::Cycle:
            return "#CYCLE!";
        case ErrorCode::Value:
            return "#VALUE!";
    }
    return "#VALUE!";
}

std::optional<std::partial_ordering> Value::compare_with_number(double  ) const {
    return std::nullopt;
}

std::optional<std::partial_ordering> Value::compare_with_string(std::string_view  ) const {
    return std::nullopt;
}

std::optional<std::partial_ordering> Value::compare_with_empty() const {
    return std::nullopt;
}

std::optional<std::partial_ordering> Value::compare_with_date(Date  ) const {
    return std::nullopt;
}

std::optional<std::string_view> Value::as_string() const {
    return std::nullopt;
}

std::optional<Date> Value::as_date() const {
    return std::nullopt;
}

ValuePtr Value::plus(const Value&  ) const {
    return nullptr;
}

ValuePtr Value::minus(const Value&  ) const {
    return nullptr;
}

std::optional<double> EmptyValue::as_number() const {
    return 0.0;
}

std::string EmptyValue::to_text() const {
    return "";
}

std::string EmptyValue::display(const NumberFormat&  ) const {
    return "";
}

std::optional<std::partial_ordering> EmptyValue::compare(const Value& other) const {
    return other.compare_with_empty();
}

std::optional<std::partial_ordering> EmptyValue::compare_with_number(double lhs) const {
    return lhs <=> 0.0;
}

std::optional<std::partial_ordering> EmptyValue::compare_with_string(std::string_view lhs) const {
    return compare_ignore_case(lhs, "");
}

std::optional<std::partial_ordering> EmptyValue::compare_with_empty() const {
    return std::partial_ordering::equivalent;
}

std::optional<std::partial_ordering> EmptyValue::compare_with_date(Date  ) const {
    return std::partial_ordering::greater;
}

std::optional<double> NumberValue::as_number() const {
    return value_;
}

std::string NumberValue::to_text() const {
    return GeneralFormat{}.format(value_);
}

std::string NumberValue::display(const NumberFormat& format) const {
    return format.format(value_);
}

std::optional<std::partial_ordering> NumberValue::compare(const Value& other) const {
    return other.compare_with_number(value_);
}

std::optional<std::partial_ordering> NumberValue::compare_with_number(double lhs) const {
    return lhs <=> value_;
}

std::optional<std::partial_ordering> NumberValue::compare_with_empty() const {
    return 0.0 <=> value_;
}

std::optional<std::string_view> StringValue::as_string() const {
    return text_;
}

ValuePtr StringValue::plus(const Value& other) const {
    const auto suffix = other.as_string();
    if (!suffix) {
        return nullptr;
    }
    std::string result = text_;
    result.append(*suffix);
    return make_string(std::move(result));
}

std::optional<double> StringValue::as_number() const {
    return std::nullopt;
}

std::string StringValue::to_text() const {
    return text_;
}

std::string StringValue::display(const NumberFormat&  ) const {
    return text_;
}

std::optional<std::partial_ordering> StringValue::compare(const Value& other) const {
    return other.compare_with_string(text_);
}

std::optional<std::partial_ordering> StringValue::compare_with_string(std::string_view lhs) const {
    return compare_ignore_case(lhs, text_);
}

std::optional<std::partial_ordering> StringValue::compare_with_empty() const {
    return compare_ignore_case("", text_);
}

std::optional<double> ErrorValue::as_number() const {
    return std::nullopt;
}

std::string ErrorValue::to_text() const {
    return std::string(error_text(code_));
}

std::string ErrorValue::display(const NumberFormat&  ) const {
    return to_text();
}

std::optional<std::partial_ordering> ErrorValue::compare(const Value&  ) const {
    return std::nullopt;
}

std::optional<double> DateValue::as_number() const {
    return static_cast<double>(date_.time_since_epoch().count());
}

std::optional<Date> DateValue::as_date() const {
    return date_;
}

std::string DateValue::to_text() const {
    return format_date(date_);
}

std::string DateValue::display(const NumberFormat&  ) const {
    return to_text();
}

std::optional<std::partial_ordering> DateValue::compare(const Value& other) const {
    return other.compare_with_date(date_);
}

std::optional<std::partial_ordering> DateValue::compare_with_empty() const {
    return std::partial_ordering::less;
}

std::optional<std::partial_ordering> DateValue::compare_with_date(Date lhs) const {
    return lhs <=> date_;
}

ValuePtr DateValue::plus(const Value& other) const {
    if (other.as_date()) {
        return make_error(ErrorCode::Value);
    }
    const std::optional<double> days = other.as_number();
    return days ? shifted(*days) : nullptr;
}

ValuePtr DateValue::minus(const Value& other) const {
    if (const std::optional<Date> date = other.as_date()) {
        return make_number(static_cast<double>((date_ - *date).count()));
    }
    const std::optional<double> days = other.as_number();
    return days ? shifted(-*days) : nullptr;
}

ValuePtr DateValue::shifted(double days) const {
    constexpr double too_many = 1e9;
    if (!std::isfinite(days) || std::abs(days) > too_many) {
        return make_error(ErrorCode::Value);
    }
    const std::optional<Date> moved = shift_date(date_, static_cast<long long>(std::trunc(days)));
    return moved ? make_date(*moved) : make_error(ErrorCode::Value);
}

ValuePtr make_number(double value) {
    return std::make_shared<const NumberValue>(value);
}

ValuePtr make_number_or_error(double value) {
    if (!std::isfinite(value)) {
        return make_error(ErrorCode::Value);
    }
    return make_number(value);
}

ValuePtr make_string(std::string text) {
    return std::make_shared<const StringValue>(std::move(text));
}

ValuePtr make_error(ErrorCode code) {
    return std::make_shared<const ErrorValue>(code);
}

ValuePtr make_date(Date date) {
    return std::make_shared<const DateValue>(date);
}

ValuePtr empty_value() {
    static const ValuePtr instance = std::make_shared<const EmptyValue>();
    return instance;
}

}
