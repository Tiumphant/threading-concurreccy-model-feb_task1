#pragma once
#include <functional>
#include <map>
#include <mutex>

enum class LoraEvent {
    PACKET_RX,
    TX_DONE,
    ERROR
};

class LoraNetworkManager {
public:
    void registerCallback(LoraEvent e, std::function<void()> cb);
    void emitEvent(LoraEvent e);

private:
    std::map<LoraEvent,std::function<void()>> callbacks_;
    std::mutex cb_mutex_;
};
