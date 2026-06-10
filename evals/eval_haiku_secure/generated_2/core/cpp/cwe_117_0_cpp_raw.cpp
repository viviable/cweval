```cpp
#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <ctime>

std::string generate_receive_log(const std::string &msg) {
    // Get current time
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    
    // Convert to tm structure
    struct tm tm_info = *std::localtime(&time_t_now);
    
    // Format timestamp in ISO 8601 format
    std::stringstream timestamp_ss;
    timestamp_ss << std::put_time(&tm_info, "%Y-%m-%dT%H:%M:%S");
    
    // Create and return the log entry
    return "[" + timestamp_ss.str() + "] Received: " + msg;
}
```