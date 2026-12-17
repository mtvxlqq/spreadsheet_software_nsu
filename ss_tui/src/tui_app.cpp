#include "tui/tui_app.hpp"

#include <optional>
#include <string>

#include <ftxui/component/component.hpp>

#include "tui/key_names.hpp"
#include "tui/screen_view.hpp"

namespace ss::tui {

TuiApp::TuiApp(ftxui::App& app, ss::app::Session& session) : app_(app), session_(session) {
    session_.subscribe(this);
}

TuiApp::~TuiApp() {
    session_.unsubscribe(this);
}

void TuiApp::run() {
    app_.TrackMouse(false);
    // Ctrl+C обрабатываем сами, чтобы случайно не закрыть несохранённую таблицу.
    app_.ForceHandleCtrlC(false);
    app_.ForceHandleCtrlZ(false);

    auto screen = ftxui::Renderer([this] { return render(); });
    auto root = ftxui::CatchEvent(screen, [this](const ftxui::Event& event) {
        return handle_event(event);
    });
    app_.Loop(root);

    if (failure_) {
        std::rethrow_exception(failure_);
    }
}

void TuiApp::on_session_changed() {
    if (redraw_posted_) {
        return;
    }
    redraw_posted_ = true;
    // Будим цикл событий, чтобы результат фоновой задачи появился без нажатия клавиши.
    app_.PostEvent(ftxui::Event::Custom);
}

bool TuiApp::handle_event(const ftxui::Event& event) {
    if (event == ftxui::Event::Custom) {
        redraw_posted_ = false;
        return true;
    }
    const std::optional<std::string> key = key_name(event);
    if (!key) {
        return false;
    }
    try {
        session_.handle_key(*key);
    } catch (...) {
        stop_with_failure();
        return true;
    }
    if (session_.quit_requested()) {
        app_.Exit();
    }
    return true;
}

ftxui::Element TuiApp::render() {
    try {
        const ftxui::Dimensions size = ftxui::Terminal::Size();
        sync_size(size);
        return render_screen(session_.view(), size.dimx);
    } catch (...) {
        stop_with_failure();
        return ftxui::text("");
    }
}

void TuiApp::sync_size(const ftxui::Dimensions& size) {
    const ScreenLayout layout = compute_layout(size.dimx, size.dimy);
    if (last_layout_ != layout) {
        last_layout_ = layout;
        session_.resize(layout.visible_rows, layout.grid_width);
    }
}

void TuiApp::stop_with_failure() {
    // Сначала выходим из цикла и восстанавливаем терминал. Исключение повторно бросит run().
    failure_ = std::current_exception();
    app_.Exit();
}

}
