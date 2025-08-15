#ifndef AIRCRAFTDATA_H
#define AIRCRAFTDATA_H

#include <string>
#include <unordered_map>

struct AircraftStats {
    std::string name;
    double stealth_rating;
    double win_probability;
    double lose_probability;
    bool can_mutual_destroy;
    bool is_bomber;
};

namespace AircraftDB {
    extern const std::unordered_map<std::string, AircraftStats> US_AIRCRAFT;
    extern const std::unordered_map<std::string, AircraftStats> ENEMY_AIRCRAFT;

    bool can_attack(const std::string& id);
    bool is_valid_aircraft(const std::string& id, bool is_us);
}

#endif // AIRCRAFTDATA_H
