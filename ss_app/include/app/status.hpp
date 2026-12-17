#pragma once

#include <string>

namespace ss::app {

struct Status {
    enum class Kind { Info, Error };

    std::string text;
    Kind kind = Kind::Info;
};

}
