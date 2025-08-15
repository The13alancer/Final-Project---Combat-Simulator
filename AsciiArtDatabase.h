#ifndef ASCII_ART_DATABASE_H
#define ASCII_ART_DATABASE_H

#include <unordered_map>
#include <string>
#include <vector>

namespace AsciiArtDB {
    std::vector<std::string> get_aircraft_art(const std::string& id);
    std::vector<std::string> get_ground_art(const std::string& id);
}

#endif // ASCII_ART_DATABASE_H
