#include "npc.hpp"
#include "../patterns/visitor.hpp"
#include <cmath>
#include <stdexcept>

std::random_device NPC::rd;
std::mt19937 NPC::gen(NPC::rd());
std::uniform_int_distribution<> NPC::dice(1, 6);

NPC::NPC(const std::string& name, int x, int y, NPCType type) 
    : name(name), x(x), y(y), alive(true), type(type) {
    if(x <= 0 || x > Config::MAP_WIDTH || y <= 0 || y > Config::MAP_HEIGHT)
        throw std::invalid_argument("Coordinates out of bounds");
}

std::string NPC::getName() const { return name; }
int NPC::getX() const { return x; }
int NPC::getY() const { return y; }
bool NPC::isAlive() const { return alive; }
NPCType NPC::getType() const { return type; }
void NPC::setAlive(bool status) { alive = status; }

double NPC::calculateDistance(const NPC& other) const {
    int dx = x - other.x, dy = y - other.y;
    return std::sqrt(dx*dx + dy*dy);
}

std::string NPC::getTypeString() const {
    switch(type) {
        case NPCType::Bandit: return "Bandit";
        case NPCType::Orc: return "Orc";
        case NPCType::Werewolf: return "Werewolf";
        default: return "Unknown";
    }
}

void NPC::moveRandom() {
    if(!alive) return;
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> direction_dist(-1, 1);
    
    int moveDist = getMoveDistance();
    
    std::uniform_int_distribution<> dist_dist(0, moveDist);
    
    int dx = direction_dist(gen) * dist_dist(gen);
    int dy = direction_dist(gen) * dist_dist(gen);
    
    int newX = x + dx;
    int newY = y + dy;
    
    if(newX > 0 && newX <= Config::MAP_WIDTH && 
       newY > 0 && newY <= Config::MAP_HEIGHT) {
        x = newX;
        y = newY;
    }
}

int NPC::rollAttackDice() const {
    return dice(gen);
}

int NPC::rollDefenseDice() const {
    return dice(gen);
}

int NPC::getMoveDistance() const {
    switch(type) {
        case NPCType::Bandit: return Config::BANDIT_MOVE_DISTANCE;
        case NPCType::Orc: return Config::ORC_MOVE_DISTANCE;
        case NPCType::Werewolf: return Config::WEREWOLF_MOVE_DISTANCE;
        default: return 0;
    }
}

int NPC::getKillDistance() const {
    switch(type) {
        case NPCType::Bandit: return Config::BANDIT_KILL_DISTANCE;
        case NPCType::Orc: return Config::ORC_KILL_DISTANCE;
        case NPCType::Werewolf: return Config::WEREWOLF_KILL_DISTANCE;
        default: return 0;
    }
}

Bandit::Bandit(const std::string& name, int x, int y) 
    : NPC(name, x, y, NPCType::Bandit) {}
void Bandit::accept(NPCVisitor& visitor) { visitor.visit(*this); }

Orc::Orc(const std::string& name, int x, int y) 
    : NPC(name, x, y, NPCType::Orc) {}
void Orc::accept(NPCVisitor& visitor) { visitor.visit(*this); }

Werewolf::Werewolf(const std::string& name, int x, int y) 
    : NPC(name, x, y, NPCType::Werewolf) {}
void Werewolf::accept(NPCVisitor& visitor) { visitor.visit(*this); }