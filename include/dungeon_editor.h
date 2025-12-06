#ifndef DUNGEON_EDITOR_H
#define DUNGEON_EDITOR_H

#include "factory.h"
#include "battle_visitor.h"
#include "observer.h"
#include <vector>
#include <memory>
#include <string>

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    Subject eventNotifier;
    LoggerObserver logger;
    ScreenObserver screen;
    
public:
    DungeonEditor();
    
    void addNPC();
    void printAll() const;
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    void battleMode();
    
    void addRandomNPCs();
    void showMenu();
    void showRules();
    
    size_t getNPCCount() const { return npcs.size(); }
    const std::vector<std::shared_ptr<NPC>>& getNPCs() const { return npcs; }
    const LoggerObserver& getLogger() const { return logger; }
    const ScreenObserver& getScreenObserver() const { return screen; }
    
    void addNPCManually(const std::string& type, const std::string& name, float x, float y) {
        auto npc = NPCFactory::createNPC(type, name, x, y);
        if (npc) {
            npcs.push_back(npc);
        }
    }
    
    void clearNPCs() {
        npcs.clear();
    }
    
    void testBattleMode(float range) {
        BattleVisitor visitor(range, &eventNotifier);
        visitor.visit(npcs);
    }
};

#endif