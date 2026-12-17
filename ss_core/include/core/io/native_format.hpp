#pragma once

#include "core/io/file_reader.hpp"
#include "core/io/file_writer.hpp"

namespace ss::core {

// Сохраняем SST 2 с формулами, стилями и ширинами столбцов.
// Старый SST 1 тоже читается, но оформления в нём нет.
class NativeFormat final : public FileReader, public FileWriter {
public:
    NativeFormat() = default;

    std::string_view name() const override;
    std::vector<std::string> extensions() const override;

    void load(std::istream& in, CellSink& sink) const override;
    void save(std::ostream& out, const CellSource& source) const override;
};

}
