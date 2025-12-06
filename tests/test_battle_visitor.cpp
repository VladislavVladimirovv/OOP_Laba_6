#include "battle_visitor.h"
#include "factory.h"
#include <gtest/gtest.h>
#include <memory>
#include <vector>

class TestObserver : public Observer {
public:
    std::vector<std::string> messages;
    
    void update(const std::string& message) override {
        messages.push_back(message);
    }
};

TEST(BattleVisitorTest, NoBattleIfOutOfRange) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(10.0f, &subject); 
    
    std::vector<std::shared_ptr<NPC>> npcs;
    npcs.push_back(NPCFactory::createNPC("Bear", "Миша", 0.0f, 0.0f));
    npcs.push_back(NPCFactory::createNPC("Elf", "Леголас", 100.0f, 100.0f)); 
    
    visitor.visit(npcs);
    
    EXPECT_TRUE(observer.messages.empty());
    EXPECT_TRUE(npcs[0]->isAlive());
    EXPECT_TRUE(npcs[1]->isAlive());
}

TEST(BattleVisitorTest, BattleInRange) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(1000.0f, &subject); 
    
    std::vector<std::shared_ptr<NPC>> npcs;
    npcs.push_back(NPCFactory::createNPC("Bear", "Миша", 0.0f, 0.0f));
    npcs.push_back(NPCFactory::createNPC("Elf", "Леголас", 10.0f, 10.0f)); 
    
    visitor.visit(npcs);
    
    EXPECT_FALSE(observer.messages.empty());
    EXPECT_TRUE(npcs[0]->isAlive()); 
    EXPECT_FALSE(npcs[1]->isAlive()); 
}

TEST(BattleVisitorTest, RobberVsRobberBattle) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(1000.0f, &subject);
    
    std::vector<std::shared_ptr<NPC>> npcs;
    npcs.push_back(NPCFactory::createNPC("Robber", "Робин", 0.0f, 0.0f));
    npcs.push_back(NPCFactory::createNPC("Robber", "Бандит", 10.0f, 10.0f));
    
    visitor.visit(npcs);
    
    bool oneDead = !npcs[0]->isAlive() || !npcs[1]->isAlive();
    EXPECT_TRUE(oneDead);
}

TEST(BattleVisitorTest, RemoveDeadNPCs) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(1000.0f, &subject);
    
    std::vector<std::shared_ptr<NPC>> npcs;
    npcs.push_back(NPCFactory::createNPC("Bear", "Миша", 0.0f, 0.0f));
    npcs.push_back(NPCFactory::createNPC("Elf", "Леголас", 10.0f, 10.0f));
    npcs.push_back(NPCFactory::createNPC("Robber", "Робин", 20.0f, 20.0f));
    
    size_t initialSize = npcs.size();
    visitor.visit(npcs);
    
    EXPECT_LE(npcs.size(), initialSize);
    
    for (const auto& npc : npcs) {
        EXPECT_TRUE(npc->isAlive());
    }
}

TEST(BattleVisitorTest, ComplexBattleScenario) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(1000.0f, &subject);
    
    std::vector<std::shared_ptr<NPC>> npcs;
    npcs.push_back(NPCFactory::createNPC("Bear", "Миша", 0.0f, 0.0f));
    npcs.push_back(NPCFactory::createNPC("Elf", "Леголас", 5.0f, 5.0f));
    npcs.push_back(NPCFactory::createNPC("Elf", "Арвен", 10.0f, 10.0f));
    npcs.push_back(NPCFactory::createNPC("Robber", "Робин", 15.0f, 15.0f));
    npcs.push_back(NPCFactory::createNPC("Robber", "Бандит", 20.0f, 20.0f));
    
    size_t initialSize = npcs.size();
    visitor.visit(npcs);
    
    EXPECT_LT(npcs.size(), initialSize);
    SUCCEED();
}

TEST(BattleVisitorTest, VisitorConstruction) {
    Subject subject;
    

    BattleVisitor visitor(50.0f, &subject);
    
    SUCCEED();
}

TEST(BattleVisitorTest, VisitorVisitEmptyVector) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(100.0f, &subject);
    
    std::vector<std::shared_ptr<NPC>> empty_npcs;
    
    visitor.visit(empty_npcs);
    
    EXPECT_TRUE(empty_npcs.empty());
    EXPECT_TRUE(observer.messages.empty());
    SUCCEED();
}

TEST(BattleVisitorTest, SingleNPCNoBattle) {
    Subject subject;
    TestObserver observer;
    subject.attach(&observer);
    
    BattleVisitor visitor(100.0f, &subject);
    
    std::vector<std::shared_ptr<NPC>> npcs;
    npcs.push_back(NPCFactory::createNPC("Bear", "Миша", 0.0f, 0.0f));
    
    visitor.visit(npcs);
    
    EXPECT_TRUE(observer.messages.empty());
    EXPECT_EQ(npcs.size(), 1);
    EXPECT_TRUE(npcs[0]->isAlive());
}