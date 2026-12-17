#pragma once

#include "app/planned_command.hpp"
#include "core/ref_mapping.hpp"

namespace ss::core {
class FunctionProvider;
}

namespace ss::app {

class StructureCommand final : public PlannedCommand {
public:
    StructureCommand(ss::core::StructureEdit edit, const ss::core::FunctionProvider& functions);

private:
    ss::core::DocumentEdit plan(const ss::core::Spreadsheet& document) const override;

    ss::core::StructureEdit edit_;
    const ss::core::FunctionProvider& functions_;
};

}
