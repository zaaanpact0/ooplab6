#pragma once
#include <memory>
#include <string>
#include <sstream>
#include <stdexcept>
#include "npc.hpp"

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(NPCType type, 
                                         const std::string& name, 
                                         int x, int y) {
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
    }
    
    static std::shared_ptr<NPC> createNPCFromString(const std::string& data) {
        size_t p1 = data.find(';'), p2 = data.find(';', p1+1), p3 = data.find(';', p2+1);
        if(p1==std::string::npos || p2==std::string::npos || p3==std::string::npos)
            throw std::invalid_argument("Invalid format");
        
        std::string typeStr = data.substr(0, p1);
        std::string name = data.substr(p1+1, p2-p1-1);
        
        int x, y;
        try {
            x = std::stoi(data.substr(p2+1, p3-p2-1));
            y = std::stoi(data.substr(p3+1));
        } catch(...) { throw std::invalid_argument("Invalid coordinates"); }
        
        NPCType type;
        if(typeStr == "Bandit") type = NPCType::Bandit;
        else if(typeStr == "Orc") type = NPCType::Orc;
        else if(typeStr == "Werewolf") type = NPCType::Werewolf;
        else throw std::invalid_argument("Unknown NPC type: " + typeStr);
        
        return createNPC(type, name, x, y);
    }
    
    static std::string npcToString(const NPC& npc) {
        std::ostringstream oss;
        oss << npc.getTypeString() << ";" << npc.getName() << ";" 
            << npc.getX() << ";" << npc.getY();
        return oss.str();
    }
};