#pragma once
#include <string>
#include <memory>
#include <random>
#include "../../include/config.hpp"

class NPCVisitor;

class NPC {
protected:
    std::string name;
    int x, y;
    bool alive;
    NPCType type;
    
    static std::random_device rd;
    static std::mt19937 gen;
    static std::uniform_int_distribution<> dice;

public:
    NPC(const std::string& name, int x, int y, NPCType type);
    virtual ~NPC() = default;

    std::string getName() const;
    int getX() const;
    int getY() const;
    bool isAlive() const;
    NPCType getType() const;
    void setAlive(bool status);

    void moveRandom();
    int rollAttackDice() const;
    int rollDefenseDice() const;
    int getMoveDistance() const;
    int getKillDistance() const;
    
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