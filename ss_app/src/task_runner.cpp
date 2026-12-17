#include "app/task_runner.hpp"

#include <exception>
#include <utility>

#include "app/main_thread_dispatcher.hpp"

namespace ss::app {

namespace {

void run(MainThreadDispatcher& dispatcher, const TaskRunner::Work& work, std::stop_token stop,
         std::atomic<bool>& done) {
    TaskRunner::Continuation next;
    try {
        next = work(stop);
    } catch (...) {
        // Передаём ошибку в главный поток: необработанное исключение здесь завершило бы программу.
        next = [error = std::current_exception()] { std::rethrow_exception(error); };
    }
    if (next && !stop.stop_requested()) {
        dispatcher.post(std::move(next));
    }
    done = true;
}

}

TaskRunner::TaskRunner(MainThreadDispatcher& dispatcher) : dispatcher_(dispatcher) {}

TaskRunner::~TaskRunner() {
    // Сначала просим остановиться все задачи. Деструкторы jthread затем дождутся их завершения.
    for (Task& task : tasks_) {
        task.thread.request_stop();
    }
}

void TaskRunner::submit(Work work) {
    remove_finished();
    auto done = std::make_shared<std::atomic<bool>>(false);
    std::jthread thread([&dispatcher = dispatcher_, work = std::move(work), done](
                            std::stop_token stop) { run(dispatcher, work, stop, *done); });
    tasks_.push_back({.done = std::move(done), .thread = std::move(thread)});
}

void TaskRunner::remove_finished() {
    tasks_.remove_if([](const Task& task) { return task.done->load(); });
}

}
