#include "GroundData.h"

namespace GroundDB {
    const std::unordered_map<std::string, GroundDefenseStats> ENEMY_DEFENSES = {
        {"S-400", {"S-400 Triumf", 0.3, 120.0, 0.9, true, true}},
        {"HQ-9", {"HQ-9/PGZ-07", 0.15, 50.0, 0.75, false, false}}
    };
}
