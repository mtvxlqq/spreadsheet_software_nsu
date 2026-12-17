#pragma once

#include <string>

namespace ss::core {

class NumberFormat {
public:
    virtual ~NumberFormat() = default;
    NumberFormat(const NumberFormat&) = delete;
    NumberFormat& operator=(const NumberFormat&) = delete;
    NumberFormat(NumberFormat&&) = delete;
    NumberFormat& operator=(NumberFormat&&) = delete;

    virtual std::string format(double value) const = 0;

protected:
    NumberFormat() = default;
};

class GeneralFormat final : public NumberFormat {
public:
    std::string format(double value) const override;
};

class FixedFormat final : public NumberFormat {
public:
    explicit FixedFormat(int digits) : digits_(digits) {}

    std::string format(double value) const override;

private:
    int digits_;
};

class PercentFormat final : public NumberFormat {
public:
    explicit PercentFormat(int digits) : digits_(digits) {}

    std::string format(double value) const override;

private:
    int digits_;
};

}
