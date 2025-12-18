#pragma once
#include <vector>
#include <memory>
#include <thread>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include "../npc/npc.hpp"
#include "../patterns/observer.hpp"

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::shared_ptr<CompositeObserver> observer;
    
    std::atomic<bool> gameRunning;
    std::thread movementThread;
    std::thread battleThread;
    std::thread printThread;
   
    std::queue<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> battleQueue;
    std::mutex battleQueueMutex;
    std::condition_variable battleCV;
    
    mutable std::shared_mutex npcsMutex;
    mutable std::mutex coutMutex;
    
public:
    DungeonEditor();
    ~DungeonEditor();
    
    void initializeGame();
    void startGame();
    void stopGame();
    void printSurvivors() const;
    
    size_t getNPCCount() const;
    size_t getAliveCount() const;
    
private:
    void movementWorker();
    void battleWorker();
    void printWorker();
    
    void addNPC(NPCType type, const std::string& name, int x, int y);
    void addNPC(std::shared_ptr<NPC> npc);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    void printMap() const;
    
    void initializeObservers();
    void generateRandomNPCs(int count);

    std::vector<std::shared_ptr<NPC>> getAliveNPCs() const;
    void processBattle(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender);
};