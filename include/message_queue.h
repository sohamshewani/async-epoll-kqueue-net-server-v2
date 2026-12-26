```cpp
#ifndef MESSAGE_QUEUE_H_
#define MESSAGE_QUEUE_H_
#include <queue>
#include <functional>

class MessageQueue {
public:
    static MessageQueue* GetInstance();
    ~MessageQueue();

    void EnqueueTask(const std::function<void()>& task);
private:
    MessageQueue();
    std::queue<std::function<void()>> tasks_;
};
#endif // MESSAGE_QUEUE_H_
