#include "../include/concrete_npcs.h"

Bear::Bear(const std::string& name, float x, float y) : NPC(name, x, y) {}

std::string Bear::getType() const { return "Bear"; }

bool Bear::canAttack(NPC* other) const {
    return dynamic_cast<Elf*>(other) != nullptr;
}

bool Bear::attack(NPC* other) {
    if (canAttack(other)) {
        other->die();
        return true;
    }
    return false;
}

Elf::Elf(const std::string& name, float x, float y) : NPC(name, x, y) {}

std::string Elf::getType() const { return "Elf"; }

bool Elf::canAttack(NPC* other) const {
    return dynamic_cast<Robber*>(other) != nullptr;
}

bool Elf::attack(NPC* other) {
    if (canAttack(other)) {
        other->die();
        return true;
    }
    return false;
}

Robber::Robber(const std::string& name, float x, float y) : NPC(name, x, y) {}

std::string Robber::getType() const { return "Robber"; }

bool Robber::canAttack(NPC* other) const {
    return dynamic_cast<Robber*>(other) != nullptr;
}

bool Robber::attack(NPC* other) {
    if (canAttack(other)) {
        other->die();
        return true;
    }
    return false;
}