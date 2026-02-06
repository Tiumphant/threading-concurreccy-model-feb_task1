cmake_minimum_required(VERSION 3.16)
project(lora_network_manager)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

# ---- Library ----
add_library(lora_lib
    src/thread_pool.cpp
    src/lora_network_manager.cpp
)

# ---- Tests ----
add_executable(test_runner
    tests/test_event_queue.cpp
    tests/test_threading.cpp   # ✅ add if you created it
)

# ---- Link ----
target_link_libraries(test_runner
    lora_lib
    gtest
    gtest_main   # ✅ THIS FIXES YOUR ERROR
    pthread
)
