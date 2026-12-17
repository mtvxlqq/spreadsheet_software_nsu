#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "app/edit_command.hpp"

namespace ss::core {
class Spreadsheet;
}

namespace ss::app {

class UndoStack final {
public:
    explicit UndoStack(std::size_t depth = 256);

    void push(std::unique_ptr<EditCommand> command) noexcept;
    bool undo(ss::core::Spreadsheet& document);
    bool redo(ss::core::Spreadsheet& document);
    void clear() noexcept;

    bool can_undo() const {
        return !done_.empty();
    }

    bool can_redo() const {
        return !undone_.empty();
    }

private:
    std::size_t depth_;
    std::vector<std::unique_ptr<EditCommand>> done_;
    std::vector<std::unique_ptr<EditCommand>> undone_;
};

}
