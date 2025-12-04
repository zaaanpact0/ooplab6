#include "dungeon_editor.hpp"
#include "../npc/npc_factory.hpp"
#include "../patterns/visitor.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

DungeonEditor::DungeonEditor() 
    : observer(std::make_shared<CompositeObserver>()) {
    initializeObservers();
}

void DungeonEditor::initializeObservers() {
    observer->addObserver(std::make_shared<ConsoleObserver>());
    observer->addObserver(std::make_shared<FileObserver>());
}

void DungeonEditor::addNPC(NPCType type, const std::string& name, int x, int y) {
    addNPC(NPCFactory::createNPC(type, name, x, y));
}

void DungeonEditor::addNPC(std::shared_ptr<NPC> npc) {
    npcs.push_back(npc);
    std::cout << "Added: " << npc->getName() << " (" << npc->getTypeString() 
              << ") at (" << npc->getX() << ", " << npc->getY() << ")" << std::endl;
}

void DungeonEditor::printAllNPCs() const {
    std::cout << "\n=== All NPCs (" << npcs.size() << ") ===" << std::endl;
    std::cout << std::left << std::setw(15) << "Type" << std::setw(20) << "Name" 
              << std::setw(10) << "X" << std::setw(10) << "Y" << std::setw(10) << "Status" << std::endl;
    std::cout << std::string(65, '-') << std::endl;
    
    for(const auto& npc : npcs) {
        std::cout << std::left << std::setw(15) << npc->getTypeString()
                  << std::setw(20) << npc->getName()
                  << std::setw(10) << npc->getX()
                  << std::setw(10) << npc->getY()
                  << std::setw(10) << (npc->isAlive() ? "Alive" : "Dead") << std::endl;
    }
}

void DungeonEditor::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    for(const auto& npc : npcs)
        file << NPCFactory::npcToString(*npc) << std::endl;
    std::cout << "Saved " << npcs.size() << " NPCs to " << filename << std::endl;
}

void DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if(!file) throw std::runtime_error("Cannot open file: " + filename);
    
    npcs.clear();
    std::string line;
    int count = 0;
    
    while(std::getline(file, line)) {
        try {
            npcs.push_back(NPCFactory::createNPCFromString(line));
            count++;
        } catch(const std::exception& e) {
            std::cerr << "Error loading: " << e.what() << std::endl;
        }
    }
    std::cout << "Loaded " << count << " NPCs from " << filename << std::endl;
}

void DungeonEditor::startBattleMode(double battleRange) {
    std::cout << "\n=== BATTLE MODE (range: " << battleRange << "m) ===" << std::endl;
    
    auto npcsCopy = npcs;
    size_t initialCount = npcs.size();
    
    for(auto& attacker : npcsCopy) {
        if(!attacker->isAlive()) continue;
        BattleVisitor visitor(attacker, npcs, battleRange, *observer);
        
        for(auto& target : npcsCopy) {
            if(target != attacker && target->isAlive())
                target->accept(visitor);
        }
    }
    
    npcs.erase(std::remove_if(npcs.begin(), npcs.end(),
        [](const std::shared_ptr<NPC>& npc) { return !npc->isAlive(); }), npcs.end());
    
    std::cout << "\nBattle finished. Survivors: " << npcs.size() 
              << "/" << initialCount << std::endl;
}

size_t DungeonEditor::getAliveCount() const {
    return std::count_if(npcs.begin(), npcs.end(),
        [](const auto& npc) { return npc->isAlive(); });
}