#pragma once

#include <ostream>
#include <string>
#include <string_view>
#include <vector>

namespace ss::core {

class CellSource;

class FileWriter {
public:
    virtual ~FileWriter() = default;
    FileWriter(const FileWriter&) = delete;
    FileWriter& operator=(const FileWriter&) = delete;
    FileWriter(FileWriter&&) = delete;
    FileWriter& operator=(FileWriter&&) = delete;

    virtual std::string_view name() const = 0;
    virtual std::vector<std::string> extensions() const = 0;
    virtual void save(std::ostream& out, const CellSource& source) const = 0;

    virtual bool keeps_formulas() const {
        return true;
    }

protected:
    FileWriter() = default;
};

}
