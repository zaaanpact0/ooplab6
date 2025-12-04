#include "npc.hpp"
#include "../patterns/visitor.hpp"
#include <cmath>
#include <stdexcept>

NPC::NPC(const std::string& name, int x, int y, NPCType type) 
    : name(name), x(x), y(y), alive(true), type(type) {
    if(x <= 0 || x > Config::MAP_WIDTH || y <= 0 || y > Config::MAP_HEIGHT)
        throw std::invalid_argument("Coordinates out of bounds");
}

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

Bandit::Bandit(const std::string& name, int x, int y) 
    : NPC(name, x, y, NPCType::Bandit) {}
void Bandit::accept(NPCVisitor& visitor) { visitor.visit(*this); }

Orc::Orc(const std::string& name, int x, int y) 
    : NPC(name, x, y, NPCType::Orc) {}
void Orc::accept(NPCVisitor& visitor) { visitor.visit(*this); }

Werewolf::Werewolf(const std::string& name, int x, int y) 
    : NPC(name, x, y, NPCType::Werewolf) {}
void Werewolf::accept(NPCVisitor& visitor) { visitor.visit(*this); }