#include "core/io/csv_writer.hpp"

#include <optional>
#include <string>

#include "core/address.hpp"
#include "core/cell_io.hpp"
#include "core/errors.hpp"

namespace ss::core {

namespace {

std::string csv_field(const std::string& text) {
    if (text.find_first_of(",\"\r\n") == std::string::npos) {
        return text;
    }
    std::string quoted = "\"";
    for (const char c : text) {
        if (c == '"') {
            quoted += '"';
        }
        quoted += c;
    }
    quoted += '"';
    return quoted;
}

}

std::string_view CsvWriter::name() const {
    return "CSV";
}

std::vector<std::string> CsvWriter::extensions() const {
    return {".csv"};
}

void CsvWriter::save(std::ostream& out, const CellSource& source) const {
    const std::optional<Range> used = source.used_range();
    if (used) {
        for (int row = 0; row <= used->to().row; ++row) {
            for (int col = 0; col <= used->to().col; ++col) {
                if (col > 0) {
                    out << ',';
                }
                out << csv_field(source.value({.row = row, .col = col})->to_text());
            }
            out << "\r\n";
        }
    }
    out.flush();
    if (!out) {
        throw FileFormatError("не удалось записать файл");
    }
}

}
