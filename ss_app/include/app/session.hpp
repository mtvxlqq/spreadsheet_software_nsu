#pragma once

#include <cstddef>
#include <exception>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "app/clipboard.hpp"
#include "app/keymap.hpp"
#include "app/line_editor.hpp"
#include "app/mode.hpp"
#include "app/session_view.hpp"
#include "app/status.hpp"
#include "app/task_runner.hpp"
#include "app/undo_stack.hpp"
#include "app/viewport.hpp"
#include "core/address.hpp"
#include "core/spreadsheet.hpp"

namespace ss::core {
class FormatRegistry;
class FunctionProvider;
class NumberFormatRegistry;
class ValueParserRegistry;
}

namespace ss::app {

class ActionRegistry;
class EditCommand;
class MainThreadDispatcher;
class SessionObserver;

class Session final : public SessionView {
public:
    using BackgroundWork = std::function<std::function<void(Session&)>(std::stop_token)>;

    Session(const ss::core::FunctionProvider& functions,
            const ss::core::ValueParserRegistry& value_parsers,
            const ss::core::FormatRegistry& formats,
            const ss::core::NumberFormatRegistry& number_formats, const ActionRegistry& actions,
            Keymap keymap, MainThreadDispatcher& dispatcher);
    ~Session() override;

    void handle_key(std::string_view key);
    void resize(int visible_rows, int grid_width);

    void move_cursor(int d_row, int d_col);
    void set_cursor(ss::core::CellAddress cell);
    void start_selection();
    ss::core::Range target_range() const;
    void set_clipboard(Clipboard clipboard);
    const std::optional<Clipboard>& clipboard() const;

    void set_mode(std::unique_ptr<Mode> mode);
    void apply_edit(std::unique_ptr<EditCommand> command);
    bool undo();
    bool redo();
    void set_status(std::string text, Status::Kind kind = Status::Kind::Info);
    void set_help_scroll(int line);

    void replace_document(std::unique_ptr<ss::core::Spreadsheet> document,
                          std::filesystem::path path);
    void import_document(std::unique_ptr<ss::core::Spreadsheet> document);
    void mark_saved(std::filesystem::path path);
    void request_quit();

    void run_in_background(BackgroundWork work);

    LineEditor& edit_line() {
        return edit_line_;
    }

    const Keymap& keymap() const {
        return keymap_;
    }

    const ActionRegistry& actions() const {
        return actions_;
    }

    const ss::core::FunctionProvider& functions() const {
        return functions_;
    }

    const ss::core::ValueParserRegistry& value_parsers() const {
        return value_parsers_;
    }

    const ss::core::FormatRegistry& formats() const {
        return formats_;
    }

    void subscribe(SessionObserver* observer);
    void unsubscribe(SessionObserver* observer);

    const SessionView& view() const {
        return *this;
    }

    const ss::core::Spreadsheet& document() const override;
    const ss::core::NumberFormatRegistry& number_formats() const override;
    ss::core::CellAddress cursor() const override;
    std::optional<ss::core::Range> selection() const override;
    const Viewport& viewport() const override;
    std::string_view mode_name() const override;
    bool edits_cell() const override;
    bool shows_help() const override;
    bool uses_command_line() const override;
    const Status& status() const override;
    const std::string& edit_buffer() const override;
    std::size_t edit_caret() const override;
    std::string formula_bar_text() const override;
    std::vector<std::string> help_lines() const override;
    int help_scroll() const override;
    bool dirty() const override;
    const std::optional<std::filesystem::path>& current_path() const override;
    bool quit_requested() const override;
    bool busy() const override;

private:
    void notify();
    void finish_background(const std::function<void(Session&)>& next,
                           const std::exception_ptr& error);
    void set_document(std::unique_ptr<ss::core::Spreadsheet> document);
    void keep_cursor_visible();
    void drop_unused_selection();

    const ss::core::FunctionProvider& functions_;
    const ss::core::ValueParserRegistry& value_parsers_;
    const ss::core::FormatRegistry& formats_;
    const ss::core::NumberFormatRegistry& number_formats_;
    const ActionRegistry& actions_;
    Keymap keymap_;
    std::unique_ptr<ss::core::Spreadsheet> document_;
    ss::core::CellAddress cursor_;
    std::optional<ss::core::CellAddress> selection_anchor_;
    std::optional<Clipboard> clipboard_;
    Viewport viewport_;
    LineEditor edit_line_;
    Status status_;
    int help_scroll_ = 0;
    UndoStack history_;
    std::unique_ptr<Mode> mode_;
    std::unique_ptr<Mode> pending_mode_;
    bool handling_key_ = false;
    bool dirty_ = false;
    std::optional<std::filesystem::path> current_path_;
    bool quit_requested_ = false;
    int background_tasks_ = 0;
    std::vector<SessionObserver*> observers_;
    std::shared_ptr<bool> alive_ = std::make_shared<bool>(true);
    TaskRunner tasks_;
};

}
