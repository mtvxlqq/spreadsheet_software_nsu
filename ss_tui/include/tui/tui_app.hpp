#pragma once

#include <exception>
#include <optional>

#include <ftxui/component/app.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/terminal.hpp>

#include "app/session.hpp"
#include "app/session_observer.hpp"
#include "tui/screen_layout.hpp"

namespace ss::tui {

class TuiApp final : public ss::app::SessionObserver {
public:
    TuiApp(ftxui::App& app, ss::app::Session& session);
    ~TuiApp() override;

    void run();

    void on_session_changed() override;

private:
    bool handle_event(const ftxui::Event& event);
    ftxui::Element render();
    void sync_size(const ftxui::Dimensions& size);
    void stop_with_failure();

    ftxui::App& app_;
    ss::app::Session& session_;
    std::optional<ScreenLayout> last_layout_;
    bool redraw_posted_ = false;
    std::exception_ptr failure_;
};

}
