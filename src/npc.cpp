#include "../include/npc.h"
#include <cmath>
#include <fstream>

NPC::NPC(const std::string& name, float x, float y) 
    : name(name), x(x), y(y), alive(true) {}

std::string NPC::getName() const { return name; }
float NPC::getX() const { return x; }
float NPC::getY() const { return y; }
bool NPC::isAlive() const { return alive; }
void NPC::die() { alive = false; }

float NPC::distanceTo(NPC* other) const {
    float dx = x - other->x;
    float dy = y - other->y;
    return std::sqrt(dx*dx + dy*dy);
}

void NPC::save(std::ofstream& file) {
    file << getType() << " " << name << " " << x << " " << y << std::endl;
}