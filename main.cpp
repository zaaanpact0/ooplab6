#include <iostream>
#include <memory>
#include <string>
#include "src/dungeon/dungeon_editor.hpp"

int main() {
    try {
        DungeonEditor editor;
        
        std::cout << "=== Dungeon Simulator ===\n";
        std::cout << "Initializing game...\n";
        
        editor.initializeGame();
        
        std::cout << "Starting game for " << Config::GAME_DURATION_SECONDS 
                  << " seconds...\n";
        std::cout << "Press Ctrl+C to stop early\n\n";
        
        editor.startGame();
        
        std::cout << "\nGame finished!\n";
        
    } catch(const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}