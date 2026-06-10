```cpp
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string generate_receive_log(const std::string &msg) {
    // Get current system time
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    
    // Format timestamp in ISO 8601 format (YYYY-MM-DDTHH:MM:SS)
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%dT%H:%M:%S");
    
    // Construct and return the log entry
    return "[" + oss.str() + "] Received: " + msg;
}
```