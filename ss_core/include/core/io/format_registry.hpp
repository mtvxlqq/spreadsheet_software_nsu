#pragma once

#include <map>
#include <memory>
#include <string>
#include <string_view>

#include "core/io/file_reader.hpp"
#include "core/io/file_writer.hpp"

namespace ss::core {

class FormatRegistry final {
public:
    void add_reader(std::shared_ptr<const FileReader> reader);
    void add_writer(std::shared_ptr<const FileWriter> writer);

    const FileReader& reader_for(std::string_view path) const;
    const FileWriter& writer_for(std::string_view path) const;

private:
    std::map<std::string, std::shared_ptr<const FileReader>> readers_;
    std::map<std::string, std::shared_ptr<const FileWriter>> writers_;
};

}
