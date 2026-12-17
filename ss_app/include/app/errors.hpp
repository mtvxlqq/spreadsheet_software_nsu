#pragma once

#include "core/errors.hpp"

namespace ss::app {


class ConfigError : public ss::core::Error {
public:
    using ss::core::Error::Error;
};

class CommandError : public ss::core::Error {
public:
    using ss::core::Error::Error;
};

}
