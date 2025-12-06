#ifndef BATTLE_VISITOR_H
#define BATTLE_VISITOR_H

#include "npc.h"
#include <vector>
#include <memory>

class BattleVisitor {
private:
    float battleRange;
    Subject* eventNotifier;
    
public:
    BattleVisitor(float range, Subject* notifier);
    void visit(std::vector<std::shared_ptr<NPC>>& npcs);
    
private:
    void processBattle(NPC* npc1, NPC* npc2);
};

#endif