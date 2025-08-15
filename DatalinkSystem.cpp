#include "DatalinkSystem.h"

void DatalinkSystem::report_threat(const std::string& id) {
    threat_queue_.push(id);
    detected_entities_[id] = true;
}

std::string DatalinkSystem::get_priority_threat() {
    if (threat_queue_.empty()) return "No threats";
    std::string threat = threat_queue_.front();
    threat_queue_.pop();
    return threat;
}

std::vector<std::string> DatalinkSystem::get_detected_entities() const {
    std::vector<std::string> result;
    for (const auto& pair : detected_entities_)
        if (pair.second) result.push_back(pair.first);
    return result;
}
