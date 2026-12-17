#pragma once

#include "core/io/file_writer.hpp"

namespace ss::core {

// В CSV записываем результаты формул. Восстановить формулы и оформление из него нельзя.
class CsvWriter final : public FileWriter {
public:
    CsvWriter() = default;

    std::string_view name() const override;
    std::vector<std::string> extensions() const override;
    void save(std::ostream& out, const CellSource& source) const override;

    bool keeps_formulas() const override {
        return false;
    }
};

}
