#include "app/planned_command.hpp"

#include <utility>

#include "core/spreadsheet.hpp"

namespace ss::app {

void PlannedCommand::apply(ss::core::Spreadsheet& document) {
    ss::core::DocumentEdit edit = plan(document);
    document.apply(edit);
    // Сохраняем план после успешной правки: только тогда её можно отменять.
    edit_ = std::move(edit);
}

void PlannedCommand::revert(ss::core::Spreadsheet& document) {
    document.apply(edit_.inverse());
}

}
