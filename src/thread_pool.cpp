#include "thread_pool.hpp"

ThreadPool::ThreadPool(size_t count) {
    for (size_t i = 0; i < count; i++) {
        workers_.emplace_back([this] {
            while (running_) {
                auto task = tasks_.pop();
                if (task) {
                    task();
                }
            }
        });
    }
}

void ThreadPool::submit(std::function<void()> task) {
    tasks_.push(task);
}

ThreadPool::~ThreadPool() {
    running_ = false;

    // wake threads
    for (size_t i = 0; i < workers_.size(); i++) {
        tasks_.push([] {});
    }

    for (auto &t : workers_) {
        if (t.joinable())
            t.join();
    }
}
