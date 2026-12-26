```cpp
#ifndef EVENT_LOOP_H_
#define EVENT_LOOP_H_
#include <vector>
#include <functional>
#include <sys/epoll.h>
#include <unistd.h>

class WorkerThread;
class NetworkHandler;

class EventLoop {
public:
    static EventLoop* GetInstance();
    ~EventLoop();

    void Run();
    void AddEpollFd(int fd, std::function<void(int)> callback);
private:
    EventLoop();
    int epoll_fd_;
    std::vector<struct epoll_event> events_; // epoll events buffer
};
#endif // EVENT_LOOP_H_
