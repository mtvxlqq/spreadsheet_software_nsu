#pragma once

#include <string>

#include "app/action.hpp"
#include "core/ref_mapping.hpp"

namespace ss::app {

class StructureAction final : public Action {
public:
    StructureAction(std::string name, std::string description, ss::core::StructureEdit::Kind kind,
                    ss::core::Axis axis);

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;

private:
    std::string name_;
    std::string description_;
    ss::core::StructureEdit::Kind kind_;
    ss::core::Axis axis_;
};

}
