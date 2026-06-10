```cpp
#include <chrono>
#include <sstream>
#include <iomanip>
#include <string>

std::string generate_receive_log(const std::string &msg) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%dT%H:%M:%S");
    
    return "[" + oss.str() + "] Received: " + msg;
}
```