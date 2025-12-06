#ifndef CONCRETE_NPCS_H
#define CONCRETE_NPCS_H

#include "npc.h"

class Bear : public NPC {
public:
    Bear(const std::string& name, float x, float y);
    std::string getType() const override;
    bool canAttack(NPC* other) const override;
    bool attack(NPC* other) override;
};

class Elf : public NPC {
public:
    Elf(const std::string& name, float x, float y);
    std::string getType() const override;
    bool canAttack(NPC* other) const override;
    bool attack(NPC* other) override;
};

class Robber : public NPC {
public:
    Robber(const std::string& name, float x, float y);
    std::string getType() const override;
    bool canAttack(NPC* other) const override;
    bool attack(NPC* other) override;
};

#endif