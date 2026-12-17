#pragma once

#include "core/io/file_reader.hpp"

namespace ss::core {

class CsvReader final : public FileReader {
public:
    CsvReader() = default;

    std::string_view name() const override;
    std::vector<std::string> extensions() const override;
    void load(std::istream& in, CellSink& sink) const override;
};

}
