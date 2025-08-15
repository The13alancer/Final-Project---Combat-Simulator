#ifndef DATALINKSYSTEM_H
#define DATALINKSYSTEM_H

#include <queue>
#include <unordered_map>
#include <vector>
#include <string>

class DatalinkSystem {
private:
    std::queue<std::string> threat_queue_;
    std::unordered_map<std::string, bool> detected_entities_;

public:
    void report_threat(const std::string& id);
    std::string get_priority_threat();
    std::vector<std::string> get_detected_entities() const;
};

#endif // DATALINKSYSTEM_H
