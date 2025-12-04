#include "npc_factory.hpp"
#include "npc.hpp"
#include <sstream>
#include <stdexcept>

std::shared_ptr<NPC> NPCFactory::createNPC(NPCType type, 
                                          const std::string& name, 
                                          int x, int y) {
    try {
        switch(type) {
            case NPCType::Bandit:
                return std::shared_ptr<NPC>(new Bandit(name, x, y));
            case NPCType::Orc:
                return std::shared_ptr<NPC>(new Orc(name, x, y));
            case NPCType::Werewolf:
                return std::shared_ptr<NPC>(new Werewolf(name, x, y));
            default:
                throw std::invalid_argument("Unknown NPC type");
        }
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Failed to create NPC: ") + e.what());
    }
}

std::shared_ptr<NPC> NPCFactory::createNPCFromString(const std::string& data) {
    size_t pos1 = data.find(';');
    if (pos1 == std::string::npos) throw std::invalid_argument("Invalid format");
    
    size_t pos2 = data.find(';', pos1 + 1);
    if (pos2 == std::string::npos) throw std::invalid_argument("Invalid format");
    
    size_t pos3 = data.find(';', pos2 + 1);
    if (pos3 == std::string::npos) throw std::invalid_argument("Invalid format");
    
    std::string typeStr = data.substr(0, pos1);
    std::string name = data.substr(pos1 + 1, pos2 - pos1 - 1);
    
    int x, y;
    try {
        x = std::stoi(data.substr(pos2 + 1, pos3 - pos2 - 1));
        y = std::stoi(data.substr(pos3 + 1));
    } catch (...) {
        throw std::invalid_argument("Invalid coordinates");
    }
    
    NPCType type;
    if (typeStr == "Bandit") type = NPCType::Bandit;
    else if (typeStr == "Orc") type = NPCType::Orc;
    else if (typeStr == "Werewolf") type = NPCType::Werewolf;
    else throw std::invalid_argument("Unknown NPC type: " + typeStr);
    
    return createNPC(type, name, x, y);
}

std::string NPCFactory::npcToString(const NPC& npc) {
    std::ostringstream oss;
    oss << npc.getTypeString() << ";" 
        << npc.getName() << ";" 
        << npc.getX() << ";" 
        << npc.getY();
    return oss.str();
}