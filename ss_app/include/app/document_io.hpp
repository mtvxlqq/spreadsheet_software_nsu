#pragma once

#include <filesystem>
#include <memory>

namespace ss::core {
class CellSource;
class FileReader;
class FileWriter;
class FunctionProvider;
class Spreadsheet;
class ValueParserRegistry;
}

namespace ss::app {

std::unique_ptr<ss::core::Spreadsheet> load_document(
    const std::filesystem::path& path, const ss::core::FileReader& reader,
    const ss::core::FunctionProvider& functions,
    const ss::core::ValueParserRegistry& value_parsers);

void save_document(const std::filesystem::path& path, const ss::core::FileWriter& writer,
                   const ss::core::CellSource& source);

}
