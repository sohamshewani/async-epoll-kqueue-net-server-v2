```cpp
#ifndef CONNECTION_POOL_H_
#define CONNECTION_POOL_H_
#include <unordered_map>
#include <string>
#include <mutex>

class ConnectionPool {
public:
    static ConnectionPool* GetInstance();
    ~ConnectionPool();

    int CreateSocket(const std::string& host, const std::string& port);
    void CloseSocket(int socket_fd);
private:
    ConnectionPool();
    std::unordered_map<int, std::string> sockets_;
};
#endif // CONNECTION_POOL_H_
