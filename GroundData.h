#ifndef GROUNDDATA_H
#define GROUNDDATA_H

#include <string>
#include <unordered_map>

struct GroundDefenseStats {
    std::string name;
    double stealth_rating;
    double air_detect_range;
    double anti_air_power;
    bool is_mobile;
    bool can_target_stealth;
};

namespace GroundDB {
    extern const std::unordered_map<std::string, GroundDefenseStats> ENEMY_DEFENSES;
}

#endif // GROUNDDATA_H
