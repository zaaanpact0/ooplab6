#include "visitor.hpp"
#include "../npc/npc.hpp"
#include "observer.hpp"
#include <iostream>

BattleVisitor::BattleVisitor(std::shared_ptr<NPC> currentNPC,
                           std::vector<std::shared_ptr<NPC>>& allNPCs,
                           double battleRange,
                           IObserver& observer)
    : currentNPC(currentNPC), allNPCs(allNPCs), 
      battleRange(battleRange), observer(observer) {}

bool BattleVisitor::tryKillWithDice(NPC& attacker, NPC& defender) {
    int attack = attacker.rollAttackDice();
    int defense = defender.rollDefenseDice();
    
    return attack > defense;
}

void BattleVisitor::visit(Bandit& bandit) {
    if(!currentNPC->isAlive() || !bandit.isAlive() || currentNPC.get() == &bandit) 
        return;
    
    double distance = currentNPC->calculateDistance(bandit);
    int requiredDistance = std::max(currentNPC->getKillDistance(), 
                                   bandit.getKillDistance());
    
    if(distance <= requiredDistance) {
        if(currentNPC->getType() == NPCType::Orc) {
            if(tryKillWithDice(*currentNPC, bandit)) {
                bandit.setAlive(false);
                observer.update(currentNPC->getName() + " (Orc) kills " + 
                               bandit.getName() + " (Bandit)");
            }
        }
        else if(currentNPC->getType() == NPCType::Werewolf) {
            if(tryKillWithDice(*currentNPC, bandit)) {
                bandit.setAlive(false);
                observer.update(currentNPC->getName() + " (Werewolf) kills " + 
                               bandit.getName() + " (Bandit)");
            }
        }
    }
}

void BattleVisitor::visit(Orc& orc) {
    if(!currentNPC->isAlive() || !orc.isAlive() || currentNPC.get() == &orc) 
        return;
    
    double distance = currentNPC->calculateDistance(orc);
    int requiredDistance = std::max(currentNPC->getKillDistance(), 
                                   orc.getKillDistance());
    
    if(distance <= requiredDistance) {
        if(currentNPC->getType() == NPCType::Bandit) {
            if(tryKillWithDice(*currentNPC, orc)) {
                orc.setAlive(false);
                observer.update(currentNPC->getName() + " (Bandit) kills " + 
                               orc.getName() + " (Orc)");
            }
        }
    }
}

void BattleVisitor::visit(Werewolf& werewolf) {
    if(!currentNPC->isAlive() || !werewolf.isAlive() || currentNPC.get() == &werewolf) 
        return;
    
    double distance = currentNPC->calculateDistance(werewolf);
    int requiredDistance = std::max(currentNPC->getKillDistance(), 
                                   werewolf.getKillDistance());
    
    if(distance <= requiredDistance) {
        if(currentNPC->getType() == NPCType::Bandit) {
            if(tryKillWithDice(*currentNPC, werewolf)) {
                werewolf.setAlive(false);
                observer.update(currentNPC->getName() + " (Bandit) kills " + 
                               werewolf.getName() + " (Werewolf)");
            }
        }
        else if(currentNPC->getType() == NPCType::Werewolf) {
            werewolf.setAlive(false);
            currentNPC->setAlive(false);
            observer.update(currentNPC->getName() + " and " + 
                           werewolf.getName() + " (Werewolves) kill each other");
        }
    }
}