```cpp
#include "event_loop.h"
#include <sys/epoll.h>
#include <unistd.h>
#include <cassert>
#include <queue>
#include <cstring>
#include <stdexcept>

EventLoop::EventLoop() : epoll_fd_(-1) {
    epoll_fd_ = epoll_create(1024);
    if (epoll_fd_ == -1) {
        throw std::runtime_error("Failed to create epoll file descriptor");
    }
}

EventLoop::~EventLoop() {
    close(epoll_fd_);
}

EventLoop* EventLoop::GetInstance() {
    static EventLoop instance;
    return &instance;
}

void EventLoop::Run() {
    assert(epoll_fd_ > 0);
    int max_events = 16;
    while (true) {
        int events_count = epoll_wait(epoll_fd_, events_.data(), static_cast<int>(events_.size()), -1);
        if (events_count == -1) {
            throw std::runtime_error("epoll_wait failed");
        }

        for (int i = 0; i < events_count; ++i) {
            int fd = events_[i].data.fd;
            auto callback = reinterpret_cast<std::function<void(int)>>((events_[i].data.u.value));
            if (callback != nullptr) {
                try {
                    callback(fd);
                } catch (const std::exception& e) {
                    // Handle exception
                    std::cerr << "EventLoop caught an exception: " << e.what() << std::endl;
                }
            }
        }
    }
}

void EventLoop::AddEpollFd(int fd, std::function<void(int)> callback) {
    assert(fd > 0);
    struct epoll_event ev = {0};
    ev.data.u.value = reinterpret_cast<uint64_t>(callback);
    if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, fd, &ev) == -1) {
        throw std::runtime_error("Failed to add epoll event for file descriptor");
    }
}
```
