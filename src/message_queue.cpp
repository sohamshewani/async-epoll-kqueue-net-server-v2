```cpp
#include "message_queue.h"
#include <cassert>

MessageQueue::MessageQueue() {}

MessageQueue::~MessageQueue() {
    while (!tasks_.empty()) {
        tasks_.front()();
        tasks_.pop();
    }
}

MessageQueue* MessageQueue::GetInstance() {
    static MessageQueue instance;
    return &instance;
}

void MessageQueue::EnqueueTask(const std::function<void()>& task) {
    assert(task != nullptr);
    tasks_.push(task);
}
```
