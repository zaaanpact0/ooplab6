#include "dungeon_editor.hpp"
#include "../npc/npc_factory.hpp"
#include "../patterns/visitor.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <random>
#include <chrono>

DungeonEditor::DungeonEditor() 
    : observer(std::make_shared<CompositeObserver>()),
      gameRunning(false) {
    initializeObservers();
}

DungeonEditor::~DungeonEditor() {
    stopGame();
}

void DungeonEditor::initializeObservers() {
    observer->addObserver(std::make_shared<ConsoleObserver>());
    observer->addObserver(std::make_shared<FileObserver>());
}

void DungeonEditor::generateRandomNPCs(int count) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> coordX(1, Config::MAP_WIDTH);
    static std::uniform_int_distribution<> coordY(1, Config::MAP_HEIGHT);
    static std::uniform_int_distribution<> typeDist(0, 2);
    
    std::lock_guard<std::shared_mutex> lock(npcsMutex);
    
    for(int i = 0; i < count; i++) {
        NPCType type = static_cast<NPCType>(typeDist(gen));
        std::string name = "NPC_" + std::to_string(i);
        int x = coordX(gen);
        int y = coordY(gen);
        
        try {
            auto npc = NPCFactory::createNPC(type, name, x, y);
            npcs.push_back(npc);
        } catch(...) {
            i--;
        }
    }
}

void DungeonEditor::initializeGame() {
    generateRandomNPCs(Config::INITIAL_NPC_COUNT);
    std::cout << "Generated " << npcs.size() << " NPCs\n";
}

void DungeonEditor::startGame() {
    gameRunning = true;
    
    movementThread = std::thread(&DungeonEditor::movementWorker, this);
    battleThread = std::thread(&DungeonEditor::battleWorker, this);
    printThread = std::thread(&DungeonEditor::printWorker, this);
    
    std::this_thread::sleep_for(std::chrono::seconds(Config::GAME_DURATION_SECONDS));
    
    stopGame();
    printSurvivors();
}

void DungeonEditor::stopGame() {
    gameRunning = false;
    
    battleCV.notify_all();
    
    if(movementThread.joinable()) movementThread.join();
    if(battleThread.joinable()) battleThread.join();
    if(printThread.joinable()) printThread.join();
}

void DungeonEditor::movementWorker() {
    while(gameRunning) {
        auto aliveNPCs = getAliveNPCs();
        for(auto& npc : aliveNPCs) {
            npc->moveRandom();
            
            for(auto& other : aliveNPCs) {
                if(npc != other) {
                    double distance = npc->calculateDistance(*other);
                    int killDistance = std::max(npc->getKillDistance(), 
                                              other->getKillDistance());
                    
                    if(distance <= killDistance) {
                        {
                            std::lock_guard<std::mutex> lock(battleQueueMutex);
                            battleQueue.push({npc, other});
                        }
                        battleCV.notify_one();
                    }
                }
            }
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void DungeonEditor::battleWorker() {
    while(gameRunning) {
        std::unique_lock<std::mutex> lock(battleQueueMutex);
        battleCV.wait(lock, [this]() { 
            return !battleQueue.empty() || !gameRunning; 
        });
        
        while(!battleQueue.empty()) {
            auto battle = battleQueue.front();
            battleQueue.pop();
            
            lock.unlock();
            processBattle(battle.first, battle.second);
            lock.lock();
        }
    }
}

void DungeonEditor::printWorker() {
    while(gameRunning) {
        printMap();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void DungeonEditor::printMap() const {
    std::lock_guard<std::mutex> coutLock(coutMutex);
    
    std::cout << "\033[2J\033[1;1H";
    std::cout << "=== DUNGEON MAP ===\n";
    
    std::shared_lock<std::shared_mutex> lock(npcsMutex);
    
    std::vector<std::vector<char>> map(Config::MAP_HEIGHT, 
                                      std::vector<char>(Config::MAP_WIDTH, '.'));
    
    for(const auto& npc : npcs) {
        if(npc->isAlive()) {
            int x = npc->getX() - 1;
            int y = npc->getY() - 1;
            
            if(x >= 0 && x < Config::MAP_WIDTH && y >= 0 && y < Config::MAP_HEIGHT) {
                char symbol = '?';
                switch(npc->getType()) {
                    case NPCType::Bandit: symbol = 'B'; break;
                    case NPCType::Orc: symbol = 'O'; break;
                    case NPCType::Werewolf: symbol = 'W'; break;
                }
                map[y][x] = symbol;
            }
        }
    }
    
    for(int y = 0; y < Config::MAP_HEIGHT; y++) {
        for(int x = 0; x < Config::MAP_WIDTH; x++) {
            std::cout << map[y][x];
        }
        std::cout << "\n";
    }
    
    std::cout << "\nAlive: " << getAliveCount() << "/" << npcs.size() << "\n";
}

void DungeonEditor::processBattle(std::shared_ptr<NPC> attacker, 
                                 std::shared_ptr<NPC> defender) {
    if(!attacker->isAlive() || !defender->isAlive()) return;
    
    BattleVisitor visitor(attacker, npcs, 
                         std::max(attacker->getKillDistance(), 
                                 defender->getKillDistance()), 
                         *observer);
    defender->accept(visitor);
    
    if(defender->isAlive() && attacker->isAlive()) {
        BattleVisitor visitor2(defender, npcs, 
                              std::max(attacker->getKillDistance(), 
                                      defender->getKillDistance()), 
                              *observer);
        attacker->accept(visitor2);
    }
}

void DungeonEditor::printSurvivors() const {
    std::lock_guard<std::mutex> coutLock(coutMutex);
    
    std::cout << "\n=== SURVIVORS (" << getAliveCount() << ") ===\n";
    
    std::shared_lock<std::shared_mutex> lock(npcsMutex);
    
    for(const auto& npc : npcs) {
        if(npc->isAlive()) {
            std::cout << npc->getName() << " (" << npc->getTypeString() 
                     << ") at (" << npc->getX() << ", " << npc->getY() << ")\n";
        }
    }
}

std::vector<std::shared_ptr<NPC>> DungeonEditor::getAliveNPCs() const {
    std::shared_lock<std::shared_mutex> lock(npcsMutex);
    
    std::vector<std::shared_ptr<NPC>> alive;
    for(const auto& npc : npcs) {
        if(npc->isAlive()) {
            alive.push_back(npc);
        }
    }
    return alive;
}

size_t DungeonEditor::getNPCCount() const {
    std::shared_lock<std::shared_mutex> lock(npcsMutex);
    return npcs.size();
}

size_t DungeonEditor::getAliveCount() const {
    std::shared_lock<std::shared_mutex> lock(npcsMutex);
    
    size_t count = 0;
    for(const auto& npc : npcs) {
        if(npc->isAlive()) count++;
    }
    return count;
}