#ifndef LOGGER_H
#define LOGGER_H

#include <vector>
#include <string>

class Logger {
private:
    std::vector<std::string> combat_log_;

public:
    void log_event(const std::string& event);
    void save_to_file() const;
    std::vector<std::string> get_recent_events(int count = 5) const;
    void clear_log();
};

#endif // LOGGER_H
