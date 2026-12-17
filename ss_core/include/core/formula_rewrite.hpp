#pragma once

#include <string>
#include <string_view>

namespace ss::core {

class FunctionProvider;
class RefMapping;

std::string rewrite_formula(std::string_view raw, const FunctionProvider& functions,
                            const RefMapping& mapping);

std::string translate_formula(std::string_view raw, const FunctionProvider& functions, int d_row,
                              int d_col);

}
