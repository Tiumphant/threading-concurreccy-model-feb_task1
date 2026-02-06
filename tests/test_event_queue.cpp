#include <gtest/gtest.h>
#include "event_queue.hpp"

TEST(EventQueue, PushPop) {
    EventQueue<int> q;
    q.push(5);
    ASSERT_EQ(q.pop(),5);
}
