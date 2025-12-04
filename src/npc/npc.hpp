#pragma once
#include <string>
#include <memory>
#include "../../include/config.hpp"

class NPCVisitor;

class NPC {
protected:
    std::string name;
    int x, y;
    bool alive;
    NPCType type;

public:
    NPC(const std::string& name, int x, int y, NPCType type);
    virtual ~NPC() = default;

    std::string getName() const { return name; }
    int getX() const { return x; }
    int getY() const { return y; }
    bool isAlive() const { return alive; }
    NPCType getType() const { return type; }
    void setAlive(bool status) { alive = status; }
    
    virtual void accept(NPCVisitor& visitor) = 0;
    double calculateDistance(const NPC& other) const;
    std::string getTypeString() const;
};

class Bandit : public NPC {
public:
    Bandit(const std::string& name, int x, int y);
    void accept(NPCVisitor& visitor) override;
};

class Orc : public NPC {
public:
    Orc(const std::string& name, int x, int y);
    void accept(NPCVisitor& visitor) override;
};

class Werewolf : public NPC {
public:
    Werewolf(const std::string& name, int x, int y);
    void accept(NPCVisitor& visitor) override;
};