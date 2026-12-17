#pragma once

#include <atomic>
#include <functional>
#include <list>
#include <memory>
#include <stop_token>
#include <thread>

namespace ss::app {

class MainThreadDispatcher;

class TaskRunner {
public:
    using Continuation = std::function<void()>;
    using Work = std::function<Continuation(std::stop_token)>;

    explicit TaskRunner(MainThreadDispatcher& dispatcher);
    ~TaskRunner();

    TaskRunner(const TaskRunner&) = delete;
    TaskRunner& operator=(const TaskRunner&) = delete;
    TaskRunner(TaskRunner&&) = delete;
    TaskRunner& operator=(TaskRunner&&) = delete;

    void submit(Work work);

private:
    struct Task {
        std::shared_ptr<std::atomic<bool>> done;
        std::jthread thread;
    };

    void remove_finished();

    MainThreadDispatcher& dispatcher_;
    std::list<Task> tasks_;
};

}
