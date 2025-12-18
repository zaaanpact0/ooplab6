#pragma once
#include <string>

enum class NPCType { Bandit, Orc, Werewolf };

namespace Config {
    const int MAP_WIDTH = 100;
    const int MAP_HEIGHT = 100;
    const std::string LOG_FILE = "log.txt";
    const std::string SAVE_FILE = "dungeon.txt";
    
    const int BANDIT_MOVE_DISTANCE = 10;
    const int BANDIT_KILL_DISTANCE = 10;
    
    const int ORC_MOVE_DISTANCE = 20;
    const int ORC_KILL_DISTANCE = 10;
    
    const int WEREWOLF_MOVE_DISTANCE = 40;
    const int WEREWOLF_KILL_DISTANCE = 5;
    
    const int INITIAL_NPC_COUNT = 50;
    const int GAME_DURATION_SECONDS = 30;
}