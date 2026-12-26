```cpp
#include "network_handler.h"
#include <iostream>

NetworkHandler::NetworkHandler() {}

NetworkHandler::~NetworkHandler() {
}

NetworkHandler* NetworkHandler::GetInstance() {
    static NetworkHandler instance;
    return &instance;
}

void NetworkHandler::HandleRequest(const std::string& request) {
    std::cout << "Handling request: " << request << std::endl;
}
```
