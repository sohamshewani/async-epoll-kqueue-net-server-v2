```cpp
#include "worker_thread.h"
#include <cassert>

WorkerThread::WorkerThread() {}

WorkerThread::~WorkerThread() {
    while (!tasks_.empty()) {
        tasks_.front()();
        tasks_.pop();
    }
}

WorkerThread* WorkerThread::GetInstance() {
    static WorkerThread instance;
    return &instance;
}

void WorkerThread::RunTask(const std::function<void()>& task) {
    assert(task != nullptr);
    tasks_.push(task);
}
```
