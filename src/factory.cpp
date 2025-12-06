#include "../include/factory.h"
#include "../include/concrete_npcs.h"

std::shared_ptr<NPC> NPCFactory::createNPC(const std::string& type, 
                                         const std::string& name, 
                                         float x, float y) {
    if (type == "Bear") {
        return std::make_shared<Bear>(name, x, y);
    } else if (type == "Elf") {
        return std::make_shared<Elf>(name, x, y);
    } else if (type == "Robber") {
        return std::make_shared<Robber>(name, x, y);
    }
    return nullptr;
}

std::shared_ptr<NPC> NPCFactory::loadFromFile(std::ifstream& file) {
    std::string type, name;
    float x, y;
    
    if (file >> type >> name >> x >> y) {
        return createNPC(type, name, x, y);
    }
    return nullptr;
}