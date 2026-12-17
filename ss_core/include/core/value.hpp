#pragma once

#include <compare>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "core/date.hpp"

namespace ss::core {

class NumberFormat;

enum class ErrorCode { Div0, Ref, Name, Cycle, Value };

std::string_view error_text(ErrorCode code);

class Value;
using ValuePtr = std::shared_ptr<const Value>;

class Value {
public:
    virtual ~Value() = default;
    Value(const Value&) = delete;
    Value& operator=(const Value&) = delete;
    Value(Value&&) = delete;
    Value& operator=(Value&&) = delete;

    virtual std::optional<double> as_number() const = 0;
    virtual std::optional<std::string_view> as_string() const;
    virtual std::optional<Date> as_date() const;
    virtual std::string to_text() const = 0;
    virtual std::string display(const NumberFormat& format) const = 0;

    virtual bool is_error() const {
        return false;
    }

    virtual bool is_empty() const {
        return false;
    }

    virtual std::optional<std::partial_ordering> compare(const Value& other) const = 0;

    virtual std::optional<std::partial_ordering> compare_with_number(double lhs) const;
    virtual std::optional<std::partial_ordering> compare_with_string(std::string_view lhs) const;
    virtual std::optional<std::partial_ordering> compare_with_empty() const;
    virtual std::optional<std::partial_ordering> compare_with_date(Date lhs) const;

    virtual ValuePtr plus(const Value& other) const;
    virtual ValuePtr minus(const Value& other) const;

protected:
    Value() = default;
};

class EmptyValue final : public Value {
public:
    std::optional<double> as_number() const override;
    std::string to_text() const override;
    std::string display(const NumberFormat& format) const override;

    bool is_empty() const override {
        return true;
    }

    std::optional<std::partial_ordering> compare(const Value& other) const override;
    std::optional<std::partial_ordering> compare_with_number(double lhs) const override;
    std::optional<std::partial_ordering> compare_with_string(std::string_view lhs) const override;
    std::optional<std::partial_ordering> compare_with_empty() const override;
    std::optional<std::partial_ordering> compare_with_date(Date lhs) const override;
};

class NumberValue final : public Value {
public:
    explicit NumberValue(double value) : value_(value) {}

    std::optional<double> as_number() const override;
    std::string to_text() const override;
    std::string display(const NumberFormat& format) const override;

    std::optional<std::partial_ordering> compare(const Value& other) const override;
    std::optional<std::partial_ordering> compare_with_number(double lhs) const override;
    std::optional<std::partial_ordering> compare_with_empty() const override;

private:
    double value_;
};

class StringValue final : public Value {
public:
    explicit StringValue(std::string text) : text_(std::move(text)) {}

    std::optional<std::string_view> as_string() const override;
    ValuePtr plus(const Value& other) const override;

    std::optional<double> as_number() const override;
    std::string to_text() const override;
    std::string display(const NumberFormat& format) const override;

    std::optional<std::partial_ordering> compare(const Value& other) const override;
    std::optional<std::partial_ordering> compare_with_string(std::string_view lhs) const override;
    std::optional<std::partial_ordering> compare_with_empty() const override;

private:
    std::string text_;
};

class ErrorValue final : public Value {
public:
    explicit ErrorValue(ErrorCode code) : code_(code) {}

    ErrorCode code() const {
        return code_;
    }

    std::optional<double> as_number() const override;
    std::string to_text() const override;
    std::string display(const NumberFormat& format) const override;

    bool is_error() const override {
        return true;
    }

    std::optional<std::partial_ordering> compare(const Value& other) const override;

private:
    ErrorCode code_;
};

class DateValue final : public Value {
public:
    explicit DateValue(Date date) : date_(date) {}

    std::optional<double> as_number() const override;
    std::optional<Date> as_date() const override;
    std::string to_text() const override;
    std::string display(const NumberFormat& format) const override;

    std::optional<std::partial_ordering> compare(const Value& other) const override;
    std::optional<std::partial_ordering> compare_with_empty() const override;
    std::optional<std::partial_ordering> compare_with_date(Date lhs) const override;

    ValuePtr plus(const Value& other) const override;
    ValuePtr minus(const Value& other) const override;

private:
    ValuePtr shifted(double days) const;

    Date date_;
};

ValuePtr make_number(double value);
ValuePtr make_number_or_error(double value);
ValuePtr make_string(std::string text);
ValuePtr make_error(ErrorCode code);
ValuePtr make_date(Date date);
ValuePtr empty_value();

}
