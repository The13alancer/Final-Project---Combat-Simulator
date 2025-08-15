#ifndef COMBATENGINE_H
#define COMBATENGINE_H

#include "AircraftData.h"
#include <random>

class CombatEngine {
private:
    std::mt19937 gen;

public:
    CombatEngine();
    std::string simulate_air_engagement(const std::string& us_id, const std::string& enemy_id);
    std::string simulate_ground_engagement(const std::string& aircraft_id, const std::string& defense_id);
    bool is_detected(double stealth_rating, double detect_range);
};

#endif // COMBATENGINE_H
