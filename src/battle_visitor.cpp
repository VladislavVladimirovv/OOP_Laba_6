#include "../include/battle_visitor.h"
#include <algorithm>
#include <random>

BattleVisitor::BattleVisitor(float range, Subject* notifier) 
    : battleRange(range), eventNotifier(notifier) {}

void BattleVisitor::visit(std::vector<std::shared_ptr<NPC>>& npcs) {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(npcs.begin(), npcs.end(), g);
    
    for (size_t i = 0; i < npcs.size(); i++) {
        if (!npcs[i]->isAlive()) continue;
        
        for (size_t j = i + 1; j < npcs.size(); j++) {
            if (!npcs[j]->isAlive()) continue;
            
            float dist = npcs[i]->distanceTo(npcs[j].get());
            if (dist <= battleRange) {
                processBattle(npcs[i].get(), npcs[j].get());
            }
        }
    }
    
    auto it = std::remove_if(npcs.begin(), npcs.end(),
        [](const std::shared_ptr<NPC>& npc) { return !npc->isAlive(); });
    npcs.erase(it, npcs.end());
}

void BattleVisitor::processBattle(NPC* npc1, NPC* npc2) {
    if (npc1->canAttack(npc2)) {
        bool killed = npc1->attack(npc2);
        if (killed) {
            std::string message = npc1->getName() + " (" + npc1->getType() + 
                                 ") убил " + npc2->getName() + " (" + npc2->getType() + ")";
            eventNotifier->notify(message);
        }
    }
    
    if (npc2->isAlive() && npc2->canAttack(npc1)) {
        bool killed = npc2->attack(npc1);
        if (killed) {
            std::string message = npc2->getName() + " (" + npc2->getType() + 
                                 ") убил " + npc1->getName() + " (" + npc1->getType() + ")";
            eventNotifier->notify(message);
        }
    }
}