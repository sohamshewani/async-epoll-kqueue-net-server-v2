```cpp
#ifndef WORKER_THREAD_H_
#define WORKER_THREAD_H_
#include <queue>
#include <functional>

class WorkerThread {
public:
    static WorkerThread* GetInstance();
    ~WorkerThread();

    void RunTask(const std::function<void()>& task);
private:
    WorkerThread();
    std::queue<std::function<void()>> tasks_;
};
#endif // WORKER_THREAD_H_
