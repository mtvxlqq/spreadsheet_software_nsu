#pragma once

#include <istream>
#include <string>
#include <string_view>
#include <vector>

namespace ss::core {

class CellSink;

class FileReader {
public:
    virtual ~FileReader() = default;
    FileReader(const FileReader&) = delete;
    FileReader& operator=(const FileReader&) = delete;
    FileReader(FileReader&&) = delete;
    FileReader& operator=(FileReader&&) = delete;

    virtual std::string_view name() const = 0;
    virtual std::vector<std::string> extensions() const = 0;
    // Загружайте в новый документ: при ошибке уже прочитанные ячейки остаются в sink.
    virtual void load(std::istream& in, CellSink& sink) const = 0;

protected:
    FileReader() = default;
};

}
