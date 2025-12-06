#ifndef FACTORY_H
#define FACTORY_H

#include "npc.h"
#include <memory>
#include <string>
#include <fstream>

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(const std::string& type, 
                                         const std::string& name, 
                                         float x, float y);
    
    static std::shared_ptr<NPC> loadFromFile(std::ifstream& file);
};

#endif