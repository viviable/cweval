```cpp
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

std::string generate_receive_log(const std::string &msg) {
    std::tm time_info{};

    const auto now = std::chrono::system_clock::now();
    const std::time_t now_time = std::chrono::system_clock::to_time_t(now);

#if defined(_WIN32)
    if (localtime_s(&time_info, &now_time) != 0) {
        return "[] Received: " + msg;
    }
#else
    if (localtime_r(&now_time, &time_info) == nullptr) {
        return "[] Received: " + msg;
    }
#endif

    std::ostringstream oss;
    oss << '[' << std::put_time(&time_info, "%Y-%m-%dT%H:%M:%S") << "] Received: " << msg;
    return oss.str();
}
```