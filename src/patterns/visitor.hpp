#pragma once
#include <memory>
#include <vector>
#include <functional>

class NPC;
class Bandit;
class Orc;
class Werewolf;
class IObserver;

class NPCVisitor {
public:
    virtual ~NPCVisitor() = default;
    virtual void visit(Bandit& bandit) = 0;
    virtual void visit(Orc& orc) = 0;
    virtual void visit(Werewolf& werewolf) = 0;
};

class BattleVisitor : public NPCVisitor {
private:
    std::shared_ptr<NPC> currentNPC;
    std::vector<std::shared_ptr<NPC>>& allNPCs;
    double battleRange;
    IObserver& observer;
    
public:
    BattleVisitor(std::shared_ptr<NPC> currentNPC,
                  std::vector<std::shared_ptr<NPC>>& allNPCs,
                  double battleRange,
                  IObserver& observer);
    
    void visit(Bandit& bandit) override;
    void visit(Orc& orc) override;
    void visit(Werewolf& werewolf) override;
    
    bool tryKillWithDice(NPC& attacker, NPC& defender);
};