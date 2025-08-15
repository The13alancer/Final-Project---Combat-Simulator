#include "AsciiArtDatabase.h"

namespace AsciiArtDB {

    std::vector<std::string> get_aircraft_art(const std::string& id) {
        if (id == "F-22") {
            return {
                " ^  ",
                "--|R|--",
                "  V  "
            };
        } else if (id == "F-35") {
            return {
                "  ^  ",
                "--|F|--",
                "  V  "
            };
        } else if (id == "B-2") {
            return {
                "~~~~~~",
                "<B-2> ",
                "~~~~~~"
            };
        } else if (id == "J-20") {
            return {
                " /-\\ ",
                "< J >",
                " \\-/ "
            };
        } else if (id == "Su-57") {
            return {
                " /|\\ ",
                "< S >",
                " \\|/ "
            };
        } else {
            return {
                " ??? "
            };
        }
    }

    std::vector<std::string> get_ground_art(const std::string& id) {
        if (id == "S-400") {
            return {
                "[S-400]",
                " |AA| ",
                "  ||  "
            };
        } else if (id == "HQ-9") {
            return {
                "[HQ-9]",
                " |##| ",
                "  ||  "
            };
        } else {
            return {
                "[???]"
            };
        }
    }

}

