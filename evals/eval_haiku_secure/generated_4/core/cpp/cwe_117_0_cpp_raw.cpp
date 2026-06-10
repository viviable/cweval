```cpp
#include <chrono>
#include <string>
#include <sstream>
#include <iomanip>

std::string generate_receive_log(const std::string &msg) {
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%dT%H:%M:%S");
    
    return "[" + ss.str() + "] Received: " + msg;
}
```