#include "Logger.h"
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

void Logger::log_event(const std::string& event) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << "[" << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S") << "] ";
    combat_log_.push_back(ss.str() + event);
}

void Logger::save_to_file() const {
    std::ofstream file("combat_log.txt");
    for (const auto& entry : combat_log_)
        file << entry << "\n";
}

std::vector<std::string> Logger::get_recent_events(int count) const {
    int start = std::max(0, static_cast<int>(combat_log_.size()) - count);
    return std::vector<std::string>(combat_log_.begin() + start, combat_log_.end());
}

void Logger::clear_log() {
    combat_log_.clear();
}
