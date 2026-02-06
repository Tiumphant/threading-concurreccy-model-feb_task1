#pragma once

#include <vector>
#include <thread>
#include <functional>
#include <atomic>

#include "event_queue.hpp"   // ✅ REQUIRED

class ThreadPool {
public:
    ThreadPool(size_t count);
    ~ThreadPool();

    void submit(std::function<void()> task);

private:
    std::vector<std::thread> workers_;
    EventQueue<std::function<void()>> tasks_;
    std::atomic<bool> running_{true};
};
