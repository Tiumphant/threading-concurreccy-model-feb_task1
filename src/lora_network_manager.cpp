#include "lora_network_manager.hpp"

void LoraNetworkManager::registerCallback(LoraEvent e,
        std::function<void()> cb) {
    std::lock_guard<std::mutex> lock(cb_mutex_);
    callbacks_[e] = cb;
}

void LoraNetworkManager::emitEvent(LoraEvent e) {
    std::lock_guard<std::mutex> lock(cb_mutex_);
    if(callbacks_.count(e))
        callbacks_[e]();
}
