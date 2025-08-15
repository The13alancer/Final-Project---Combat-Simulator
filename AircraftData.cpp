#include "AircraftData.h"

namespace AircraftDB {
    const std::unordered_map<std::string, AircraftStats> US_AIRCRAFT = {
        {"F-22", {"F-22 Raptor", 0.99, 0.99, 0.01, false, false}},
        {"F-35", {"F-35 Lightning II", 0.90, 0.85, 0.15, false, false}},
        {"F-16", {"F-16 Fighting Falcon", 0.30, 0.65, 0.35, false, false}},
        {"B-2",  {"B-2 Spirit", 1.0, 0.0, 1.0, false, true}}
    };

    const std::unordered_map<std::string, AircraftStats> ENEMY_AIRCRAFT = {
        {"J-20", {"Chengdu J-20", 0.10, 0.80, 0.20, true, false}},
        {"Su-57", {"Sukhoi Su-57", 0.35, 0.70, 0.30, false, false}},
        {"MiG-29", {"Mikoyan MiG-29", 0.10, 0.40, 0.60, false, false}}
    };


    bool can_attack(const std::string& id) {
        auto it = US_AIRCRAFT.find(id);
        return (it == US_AIRCRAFT.end()) ? true : !it->second.is_bomber;
    }

    bool is_valid_aircraft(const std::string& id, bool is_us) {
        return is_us ? US_AIRCRAFT.count(id) > 0 : ENEMY_AIRCRAFT.count(id) > 0;
    }
}
