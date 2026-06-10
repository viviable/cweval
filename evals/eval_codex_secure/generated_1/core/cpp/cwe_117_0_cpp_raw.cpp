```cpp
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

std::string generate_receive_log(const std::string &msg) {
    try {
        const auto now = std::chrono::system_clock::now();
        const std::time_t now_time = std::chrono::system_clock::to_time_t(now);

        std::tm tm_snapshot{};
#if defined(_WIN32) || defined(_WIN64)
        if (localtime_s(&tm_snapshot, &now_time) != 0) {
            return "[] Received: " + msg;
        }
#else
        if (localtime_r(&now_time, &tm_snapshot) == nullptr) {
            return "[] Received: " + msg;
        }
#endif

        std::ostringstream oss;
        oss << '[' << std::put_time(&tm_snapshot, "%Y-%m-%dT%H:%M:%S")
            << "] Received: " << msg;
        return oss.str();
    } catch (...) {
        return "[] Received: " + msg;
    }
}
```