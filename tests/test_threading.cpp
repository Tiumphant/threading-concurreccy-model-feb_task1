#include <gtest/gtest.h>
#include "thread_pool.hpp"
#include <atomic>
#include <chrono>
#include <thread>

TEST(ThreadPoolTest, ExecutesTasks) {
    ThreadPool pool(3);

    std::atomic<int> counter{0};

    for(int i=0;i<10;i++) {
        pool.submit([&counter]{
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            counter++;
        });
    }

    std::this_thread::sleep_for(std::chrono::seconds(1));

    ASSERT_EQ(counter.load(), 10);
}

TEST(ThreadPoolTest, ConcurrentExecution) {
    ThreadPool pool(2);

    std::atomic<int> value{0};

    pool.submit([&]{ value += 1; });
    pool.submit([&]{ value += 2; });

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    ASSERT_EQ(value.load(), 3);
}
