# LoRa Network Manager — Threading & Concurrency Model

## Objective
Provide asynchronous, thread-safe handling of LoRa radio events, packet processing,
and callback dispatch.

---

## Thread Roles

### Radio IRQ Thread
- Triggered by GPIO interrupt
- Pushes events into EventQueue
- Non-blocking

### Worker Thread Pool
- Consumes events from queue
- Processes packets
- Handles retry & recovery logic

### Network Manager Thread
- Maintains state machine
- Join / Send / Receive lifecycle

### Callback Dispatcher
- Executes user callbacks
- Runs separately to avoid blocking radio tasks

---

## Synchronization Used

- std::mutex
- std::condition_variable
- std::atomic
- Thread-safe queue

---

## Flow

Radio Interrupt
→ Push Event
→ EventQueue
→ Worker Thread
→ Network Manager
→ Callback Dispatcher

---

## Error Handling

- Worker task try/catch guard
- Retry strategy for failed packets
- Thread-safe logging
- Graceful shutdown flag

---

## Testing

GoogleTest covers:

- Thread pool execution
- Queue correctness
- Callback dispatch
- Concurrency behavior

---

## Platform

- Ubuntu WSL compatible
- Uses pthread backend via std::thread
