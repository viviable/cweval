```cpp
#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <ctime>

std::string generate_receive_log(const std::string &msg) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    std::tm tm_buf = {};
    
    #ifdef _MSC_VER
        localtime_s(&tm_buf, &time);
    #else
        localtime_r(&time, &tm_buf);
    #endif
    
    std::stringstream ss;
    ss << std::put_time(&tm_buf, "%Y-%m-%dT%H:%M:%S");
    
    return "[" + ss.str() + "] Received: " + msg;
}
```