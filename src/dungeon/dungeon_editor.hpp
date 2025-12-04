#pragma once
#include <vector>
#include <memory>
#include "../npc/npc.hpp"
#include "../patterns/observer.hpp"

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::shared_ptr<CompositeObserver> observer;
    
public:
    DungeonEditor();
    
    void addNPC(NPCType type, const std::string& name, int x, int y);
    void addNPC(std::shared_ptr<NPC> npc);
    void printAllNPCs() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void startBattleMode(double battleRange);
    
    size_t getNPCCount() const { return npcs.size(); }
    size_t getAliveCount() const;
    
private:
    void initializeObservers();
};