#include "CombatEngine.h"
#include "GroundData.h"
#include <random>

CombatEngine::CombatEngine() : gen(std::random_device{}()) {}

std::string CombatEngine::simulate_air_engagement(const std::string& us_id, const std::string& enemy_id) {
    const auto& us = AircraftDB::US_AIRCRAFT.at(us_id);
    const auto& enemy = AircraftDB::ENEMY_AIRCRAFT.at(enemy_id);

    if (us.is_bomber) return us.name + " cannot engage in air combat";

    std::uniform_real_distribution<double> dis(0.0, 1.0);
    double roll = dis(gen);

    if (roll <= us.win_probability) return us.name + " destroys " + enemy.name;
    else if (roll <= us.win_probability + enemy.win_probability) return enemy.name + " destroys " + us.name;
    return "Both aircraft disengage";
}

std::string CombatEngine::simulate_ground_engagement(const std::string& aircraft_id, const std::string& defense_id) {
    const auto& aircraft = AircraftDB::US_AIRCRAFT.at(aircraft_id);
    const auto& defense = GroundDB::ENEMY_DEFENSES.at(defense_id);

    if (!is_detected(aircraft.stealth_rating, defense.air_detect_range))
        return aircraft.name + " evades " + defense.name;

    std::uniform_real_distribution<double> dis(0.0, 1.0);
    return dis(gen) <= defense.anti_air_power
        ? aircraft.name + " DESTROYED by " + defense.name
        : defense.name + " misses " + aircraft.name;
}

bool CombatEngine::is_detected(double stealth_rating, double detect_range) {
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    double detection_chance = (1.0 - stealth_rating) * (detect_range / 100.0);
    return dis(gen) < detection_chance;
}
