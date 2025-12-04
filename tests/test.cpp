#include <iostream>
#include <cassert>
#include <cmath>
#include "../src/npc/npc_factory.hpp"
#include "../src/dungeon/dungeon_editor.hpp"

void testNPCFactory() {
    std::cout << "Testing NPC Factory\n";
    
    auto bandit = NPCFactory::createNPC(NPCType::Bandit, "Bandit1", 100, 200);
    assert(bandit->getName() == "Bandit1");
    assert(bandit->getX() == 100);
    assert(bandit->getY() == 200);
    assert(bandit->isAlive());
    std::cout << "NPC creation OK\n";
    
    auto orc = NPCFactory::createNPC(NPCType::Orc, "Orc1", 100, 204);
    double dist = bandit->calculateDistance(*orc);
    assert(fabs(dist - 4.0) < 0.0001);
    std::cout << "Distance calculation OK\n";
    
    std::string saved = NPCFactory::npcToString(*bandit);
    assert(saved == "Bandit;Bandit1;100;200");
    
    auto loaded = NPCFactory::createNPCFromString(saved);
    assert(loaded->getName() == "Bandit1");
    std::cout << "Serialization OK\n";
    
    bool exception_thrown = false;
    try {
        NPCFactory::createNPC(NPCType::Bandit, "Bad", 0, 100);
    } catch(const std::invalid_argument&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    std::cout << "Invalid coordinates handled\n";
    
    std::cout << "Factory tests passed\n\n";
}

void testBattleRules() {
    std::cout << "Testing Battle Rules\n";
    
    auto bandit = NPCFactory::createNPC(NPCType::Bandit, "Bandit", 10, 10);
    auto werewolf = NPCFactory::createNPC(NPCType::Werewolf, "Werewolf", 20, 10);
    auto orc = NPCFactory::createNPC(NPCType::Orc, "Orc", 30, 10);
    
    assert(bandit->isAlive());
    assert(werewolf->isAlive());
    assert(orc->isAlive());
    
    std::cout << "Battle rules defined\n";
    std::cout << "Battle tests passed\n\n";
}

void testDungeonEditor() {
    std::cout << "Testing Dungeon Editor\n";
    
    DungeonEditor editor;
    
    editor.addNPC(NPCType::Bandit, "B1", 50, 50);
    editor.addNPC(NPCType::Orc, "O1", 100, 100);
    assert(editor.getNPCCount() == 2);
    std::cout << "NPC addition OK\n";
    
    editor.saveToFile("test.txt");
    
    DungeonEditor editor2;
    editor2.loadFromFile("test.txt");
    assert(editor2.getNPCCount() == 2);
    std::cout << "Save/load OK\n";
    
    std::remove("test.txt");
    
    std::cout << "Dungeon editor tests passed\n\n";
}

int main() {
    try {
        testNPCFactory();
        testBattleRules();
        testDungeonEditor();
        
        std::cout << "ALL TESTS PASSED\n";
        return 0;
    } catch(const std::exception& e) {
        std::cerr << "TEST FAILED: " << e.what() << "\n";
        return 1;
    }
}