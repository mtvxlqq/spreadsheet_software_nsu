#pragma once

#include "app/edit_command.hpp"
#include "core/document_edit.hpp"

namespace ss::app {

class PlannedCommand : public EditCommand {
public:
    void apply(ss::core::Spreadsheet& document) final;
    void revert(ss::core::Spreadsheet& document) final;

protected:
    PlannedCommand() = default;

    virtual ss::core::DocumentEdit plan(const ss::core::Spreadsheet& document) const = 0;

private:
    ss::core::DocumentEdit edit_;
};

}
