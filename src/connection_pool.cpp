```cpp
#include "connection_pool.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdexcept>

ConnectionPool::ConnectionPool() {}

ConnectionPool::~ConnectionPool() {
    for (const auto& entry : sockets_) {
        close(entry.first);
    }
}

ConnectionPool* ConnectionPool::GetInstance() {
    static ConnectionPool instance;
    return &instance;
}

int ConnectionPool::CreateSocket(const std::string& host, const std::string& port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        throw std::runtime_error("Failed to create socket");
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(std::stoi(port));
    if (inet_pton(AF_INET, host.c_str(), &addr.sin_addr) <= 0) {
        throw std::runtime_error("Invalid address");
    }

    if (connect(sockfd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        close(sockfd);
        throw std::runtime_error("Failed to connect");
    }

    sockets_[sockfd] = host + ":" + port;
    return sockfd;
}

void ConnectionPool::CloseSocket(int socket_fd) {
    if (sockets_.find(socket_fd) != sockets_.end()) {
        close(socket_fd);
        sockets_.erase(socket_fd);
    }
}
```
