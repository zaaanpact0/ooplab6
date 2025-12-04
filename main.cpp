#include <iostream>
#include <memory>
#include <string>
#include "src/dungeon/dungeon_editor.hpp"

using namespace std;

void printMenu();
void addNPCFromInput(DungeonEditor& editor);
void handleBattleMode(DungeonEditor& editor);

int main() {
    DungeonEditor editor;
    
    cout << "=== Dungeon Editor for Balagur Fate 3 ===\n" << endl;
    
    while (true) {
        printMenu();
        int choice; cin >> choice; cin.ignore();
        
        try {
            switch(choice) {
                case 1: addNPCFromInput(editor); break;
                case 2: editor.printAllNPCs(); break;
                case 3: editor.saveToFile(Config::SAVE_FILE); break;
                case 4: editor.loadFromFile(Config::SAVE_FILE); break;
                case 5: handleBattleMode(editor); break;
                case 6: cout << "Goodbye!\n"; return 0;
                default: cout << "Invalid choice!\n";
            }
        } catch(const exception& e) {
            cerr << "Error: " << e.what() << endl;
        }
    }
}

void printMenu() {
    cout << "\n=== Main Menu ===" << endl
         << "1. Add new NPC" << endl
         << "2. Show all NPCs" << endl
         << "3. Save to file" << endl
         << "4. Load from file" << endl
         << "5. Start battle mode" << endl
         << "6. Exit" << endl
         << "Choice: ";
}

void addNPCFromInput(DungeonEditor& editor) {
    cout << "\nSelect NPC type:\n1. Bandit\n2. Orc\n3. Werewolf\nChoice: ";
    int typeChoice; cin >> typeChoice; cin.ignore();
    
    NPCType type;
    switch(typeChoice) {
        case 1: type = NPCType::Bandit; break;
        case 2: type = NPCType::Orc; break;
        case 3: type = NPCType::Werewolf; break;
        default: throw invalid_argument("Invalid NPC type");
    }
    
    cout << "Enter NPC name: ";
    string name; getline(cin, name);
    if(name.empty()) name = "Unnamed";
    
    cout << "Enter X (0 < X <= " << Config::MAP_WIDTH << "): ";
    int x; cin >> x;
    
    cout << "Enter Y (0 < Y <= " << Config::MAP_HEIGHT << "): ";
    int y; cin >> y;
    
    editor.addNPC(type, name, x, y);
}

void handleBattleMode(DungeonEditor& editor) {
    if(editor.getNPCCount() < 2) {
        cout << "Need at least 2 NPCs!\n"; return;
    }
    
    cout << "Enter battle range: ";
    double range; cin >> range;
    if(range > 0) editor.startBattleMode(range);
}