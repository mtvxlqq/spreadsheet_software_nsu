#pragma once

#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "app/status.hpp"
#include "app/viewport.hpp"
#include "core/address.hpp"

namespace ss::core {
class NumberFormatRegistry;
class Spreadsheet;
}

namespace ss::app {

class SessionView {
public:
    virtual ~SessionView() = default;
    SessionView(const SessionView&) = delete;
    SessionView& operator=(const SessionView&) = delete;
    SessionView(SessionView&&) = delete;
    SessionView& operator=(SessionView&&) = delete;

    virtual const ss::core::Spreadsheet& document() const = 0;
    virtual const ss::core::NumberFormatRegistry& number_formats() const = 0;
    virtual ss::core::CellAddress cursor() const = 0;
    virtual std::optional<ss::core::Range> selection() const = 0;
    virtual const Viewport& viewport() const = 0;
    virtual std::string_view mode_name() const = 0;
    virtual bool edits_cell() const = 0;
    virtual bool shows_help() const = 0;
    virtual bool uses_command_line() const = 0;
    virtual const Status& status() const = 0;
    virtual const std::string& edit_buffer() const = 0;
    virtual std::size_t edit_caret() const = 0;
    virtual std::string formula_bar_text() const = 0;
    virtual std::vector<std::string> help_lines() const = 0;
    virtual int help_scroll() const = 0;
    virtual bool dirty() const = 0;
    virtual const std::optional<std::filesystem::path>& current_path() const = 0;
    virtual bool quit_requested() const = 0;
    virtual bool busy() const = 0;

protected:
    SessionView() = default;
};

}
