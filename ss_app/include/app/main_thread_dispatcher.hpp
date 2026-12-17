#pragma once

#include <functional>

namespace ss::app {

class MainThreadDispatcher {
public:
    virtual ~MainThreadDispatcher() = default;
    MainThreadDispatcher(const MainThreadDispatcher&) = delete;
    MainThreadDispatcher& operator=(const MainThreadDispatcher&) = delete;
    MainThreadDispatcher(MainThreadDispatcher&&) = delete;
    MainThreadDispatcher& operator=(MainThreadDispatcher&&) = delete;

    // Вызывается из рабочих потоков. Очередь должна быть потокобезопасной,
    // а сама задача должна выполняться в главном потоке.
    virtual void post(std::function<void()> task) = 0;

protected:
    MainThreadDispatcher() = default;
};

}
