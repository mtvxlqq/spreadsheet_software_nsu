#pragma once

#include <functional>
#include <utility>

#include <ftxui/component/app.hpp>

#include "app/main_thread_dispatcher.hpp"

namespace ss::tui {

class FtxuiDispatcher final : public ss::app::MainThreadDispatcher {
public:
    explicit FtxuiDispatcher(ftxui::App& app) : app_(app) {}

    void post(std::function<void()> task) override {
        app_.Post(std::move(task));
    }

private:
    ftxui::App& app_;
};

}
