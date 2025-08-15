#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include "GridVisualizer.h"
#include "AsciiArtDatabase.h"
#include "AircraftData.h"
#include "DatalinkSystem.h"
#include "CombatEngine.h"
#include "Logger.h"

// === Entity Builders ===
GridEntity create_aircraft_entity(const std::string& id, int x, int y) {
    return {id, x, y, AsciiArtDB::get_aircraft_art(id)};
}

GridEntity create_awacs_entity(int x, int y) {
    return {"AWACS", x, y, {"[A]"}};
}

GridEntity create_missile(int x, int y) {
    return {"Missile", x, y, {" * "}};
}

void wait_frame() {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

std::string prompt_aircraft_selection(bool is_us) {
    std::cout << "Choose a " << (is_us ? "US" : "enemy") << " aircraft:\n";
    const auto& db = is_us ? AircraftDB::US_AIRCRAFT : AircraftDB::ENEMY_AIRCRAFT;
    for (const auto& [id, stats] : db) {
        std::cout << "- " << id << ": " << stats.name << "\n";
    }

    std::string choice;
    while (true) {
        std::cout << "Enter aircraft ID: ";
        std::cin >> choice;
        if (AircraftDB::is_valid_aircraft(choice, is_us)) break;
        std::cout << "Invalid input. Try again.\n";
    }
    return choice;
}

int main() {
    GridVisualizer grid(40, 15);
    DatalinkSystem datalink;
    CombatEngine engine;
    Logger logger;

    std::string us_id = prompt_aircraft_selection(true);
    std::string enemy_id = prompt_aircraft_selection(false);

    // Entity setup
    GridEntity us_aircraft = create_aircraft_entity(us_id, 17, 11);
    GridEntity enemy_aircraft = create_aircraft_entity(enemy_id, 17, 1);
    GridEntity awacs = create_awacs_entity(2, 7);
    GridEntity missile = create_missile(us_aircraft.x + 2, us_aircraft.y - 1);

    datalink.report_threat(enemy_id);
    logger.log_event("AWACS detected " + enemy_id);

    // Detection check
    bool visible = engine.is_detected(AircraftDB::ENEMY_AIRCRAFT.at(enemy_id).stealth_rating, 100.0);
    if (!visible) {
        std::cout << "\nAWACS could not confirm target. Mission aborted.\n";
        logger.log_event("AWACS failed to confirm " + enemy_id + ". No engagement.");
        return 0;
    }

    std::cout << "\nAWACS confirmed target. Launching engagement.\n";
    logger.log_event(us_id + " assigned to engage " + enemy_id);

    // Frame 1
    grid.clear_grid();
    grid.place_entity(awacs);
    grid.place_entity(us_aircraft);
    grid.place_entity(enemy_aircraft);
    grid.render();
    wait_frame();

    // Frame 2: missile launch
    grid.clear_grid();
    grid.place_entity(awacs);
    grid.place_entity(us_aircraft);
    grid.place_entity(enemy_aircraft);
    grid.place_entity(missile);
    grid.render();
    wait_frame();

    // Missile animation
    for (int i = 0; i < 4; ++i) {
        missile.y -= 1;
        grid.clear_grid();
        grid.place_entity(awacs);
        grid.place_entity(us_aircraft);
        grid.place_entity(enemy_aircraft);
        grid.place_entity(missile);
        grid.render();
        wait_frame();
    }

    // Outcome logic
    bool missile_hits = true;
    std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    if (enemy_id == "J-20") {
        if (us_id == "F-16" || us_id == "F-18") missile_hits = false;
        else if (us_id == "F-22") missile_hits = dis(gen) < 0.6;
    }

    if (missile_hits) {
        logger.log_event(us_id + " missile hit " + enemy_id);
        grid.clear_grid();
        grid.place_entity(awacs);
        grid.place_entity(us_aircraft);
        grid.place_explosion(enemy_aircraft.x + 2, enemy_aircraft.y + 1);
        grid.render();
        std::cout << "\n>>> TARGET DESTROYED <<<\n";
        logger.log_event(enemy_id + " destroyed.");
    } else {
        logger.log_event(us_id + " missile missed " + enemy_id);
        std::cout << "\n>>> MISSILE MISSED - ENEMY COUNTERATTACK <<<\n";

        // Enemy fires at AWACS or fighter
        bool attack_awacs = dis(gen) < 0.3; // 30% chance AWACS is targeted
        GridEntity enemy_missile = create_missile(enemy_aircraft.x + 2, enemy_aircraft.y + 3);

        for (int i = 0; i < 4; ++i) {
            enemy_missile.y += 1;
            grid.clear_grid();
            grid.place_entity(awacs);
            grid.place_entity(us_aircraft);
            grid.place_entity(enemy_aircraft);
            grid.place_entity(enemy_missile);
            grid.render();
            wait_frame();
        }

        if (attack_awacs) {
            logger.log_event("Enemy missile hit AWACS.");
            grid.clear_grid();
            grid.place_explosion(awacs.x + 1, awacs.y);
            grid.place_entity(us_aircraft);
            grid.place_entity(enemy_aircraft);
            grid.render();
            std::cout << "\nAWACS DOWN. MISSION COMPROMISED.\n";
        } else {
            bool us_destroyed = (us_id == "F-16");
            if (us_destroyed) {
                logger.log_event(us_id + " destroyed by counterattack.");
                grid.clear_grid();
                grid.place_entity(enemy_aircraft);
                grid.place_entity(awacs);
                grid.place_explosion(us_aircraft.x + 2, us_aircraft.y + 1);
                grid.render();
                std::cout << "\n" << us_id << " DESTROYED.\n";
            } else {
                logger.log_event(us_id + " evaded counterattack.");
                std::cout << "\n" << us_id << " DODGED. DRAW.\n";
            }
        }
    }

    logger.save_to_file();
    return 0;
}
