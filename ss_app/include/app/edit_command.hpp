#pragma once

namespace ss::core {
class Spreadsheet;
}

namespace ss::app {

class EditCommand {
public:
    virtual ~EditCommand() = default;
    EditCommand(const EditCommand&) = delete;
    EditCommand& operator=(const EditCommand&) = delete;
    EditCommand(EditCommand&&) = delete;
    EditCommand& operator=(EditCommand&&) = delete;

    virtual void apply(ss::core::Spreadsheet& document) = 0;
    virtual void revert(ss::core::Spreadsheet& document) = 0;

protected:
    EditCommand() = default;
};

}
