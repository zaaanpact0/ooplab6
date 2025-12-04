#pragma once
#include <string>

enum class NPCType { Bandit, Orc, Werewolf };

namespace Config {
    const int MAP_WIDTH = 500;
    const int MAP_HEIGHT = 500;
    const std::string LOG_FILE = "log.txt";
    const std::string SAVE_FILE = "dungeon.txt";
}