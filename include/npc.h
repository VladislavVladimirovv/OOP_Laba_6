#ifndef NPC_H
#define NPC_H

#include "observer.h"
#include <string>
#include <memory>

class NPC : public Subject {
protected:
    std::string name;
    float x, y;
    bool alive;
    
public:
    NPC(const std::string& name, float x, float y);
    virtual ~NPC() = default;
    
    virtual std::string getType() const = 0;
    virtual bool canAttack(NPC* other) const = 0;
    virtual bool attack(NPC* other) = 0;
    
    std::string getName() const;
    float getX() const;
    float getY() const;
    bool isAlive() const;
    void die();
    
    float distanceTo(NPC* other) const;
    virtual void save(std::ofstream& file);
};

#endif