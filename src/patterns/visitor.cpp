#include "visitor.hpp"
#include "../npc/npc.hpp"
#include "observer.hpp"

BattleVisitor::BattleVisitor(std::shared_ptr<NPC> currentNPC,
                           std::vector<std::shared_ptr<NPC>>& allNPCs,
                           double battleRange,
                           IObserver& observer)
    : currentNPC(currentNPC), allNPCs(allNPCs), 
      battleRange(battleRange), observer(observer) {}

void BattleVisitor::visit(Bandit& bandit) {
    if(!currentNPC->isAlive() || !bandit.isAlive() || currentNPC.get() == &bandit) 
        return;
    
    if(currentNPC->calculateDistance(bandit) <= battleRange) {
        if(currentNPC->getType() == NPCType::Orc) {
            bandit.setAlive(false);
            observer.update(currentNPC->getName() + " (Orc) kills " + 
                           bandit.getName() + " (Bandit)");
        }
        else if(currentNPC->getType() == NPCType::Werewolf) {
            bandit.setAlive(false);
            observer.update(currentNPC->getName() + " (Werewolf) kills " + 
                           bandit.getName() + " (Bandit)");
        }
    }
}

void BattleVisitor::visit(Orc& orc) {
    if(!currentNPC->isAlive() || !orc.isAlive() || currentNPC.get() == &orc) 
        return;
    
    if(currentNPC->calculateDistance(orc) <= battleRange) {
    }
}

void BattleVisitor::visit(Werewolf& werewolf) {
    if(!currentNPC->isAlive() || !werewolf.isAlive() || currentNPC.get() == &werewolf) 
        return;
    
    if(currentNPC->calculateDistance(werewolf) <= battleRange) {
        if(currentNPC->getType() == NPCType::Bandit) {
            werewolf.setAlive(false);
            observer.update(currentNPC->getName() + " (Bandit) kills " + 
                           werewolf.getName() + " (Werewolf)");
        }
        else if(currentNPC->getType() == NPCType::Werewolf) {
            werewolf.setAlive(false);
            currentNPC->setAlive(false);
            observer.update(currentNPC->getName() + " and " + 
                           werewolf.getName() + " (Werewolves) kill each other");
        }
    }
}