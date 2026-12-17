#pragma once

#include <optional>
#include <string_view>

#include "core/cell.hpp"

namespace ss::core {

class FunctionProvider;
class ValueParserRegistry;

// Убираем пробелы по краям. Знак = начинает формулу, апостроф задаёт текст.
// Остальной ввод пробуем распознать как значение; пустая строка очищает ячейку.
class CellInputParser {
public:
    CellInputParser(const FunctionProvider& functions, const ValueParserRegistry& value_parsers)
        : functions_(functions), value_parsers_(value_parsers) {}

    std::optional<Cell> parse(std::string_view input) const;

private:
    const FunctionProvider& functions_;
    const ValueParserRegistry& value_parsers_;
};

}
