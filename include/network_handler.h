```cpp
#ifndef NETWORK_HANDLER_H_
#define NETWORK_HANDLER_H_
#include <functional>
#include <string>

class NetworkHandler {
public:
    static NetworkHandler* GetInstance();
    ~NetworkHandler();

    void HandleRequest(const std::string& request);
private:
    NetworkHandler();
};
#endif // NETWORK_HANDLER_H_
