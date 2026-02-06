#include "logger.hpp"
#include <iostream>
#include <mutex>
#include <chrono>
#include <ctime>

static std::mutex log_mutex;

static std::string currentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    return std::string(std::ctime(&t));
}

void Logger::info(const std::string& msg) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::cout << "[INFO] " << currentTime() << " : " << msg << std::endl;
}

void Logger::error(const std::string& msg) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::cerr << "[ERROR] " << currentTime() << " : " << msg << std::endl;
}

void Logger::debug(const std::string& msg) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::cout << "[DEBUG] " << currentTime() << " : " << msg << std::endl;
}
