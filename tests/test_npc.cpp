#include "concrete_npcs.h"
#include "factory.h"
#include <gtest/gtest.h>
#include <memory>

TEST(NPCTest, BearCreation) {
    Bear bear("Миша", 100.0f, 200.0f);
    
    EXPECT_EQ(bear.getType(), "Bear");
    EXPECT_EQ(bear.getName(), "Миша");
    EXPECT_FLOAT_EQ(bear.getX(), 100.0f);
    EXPECT_FLOAT_EQ(bear.getY(), 200.0f);
    EXPECT_TRUE(bear.isAlive());
}

TEST(NPCTest, ElfCreation) {
    Elf elf("Леголас", 150.0f, 250.0f);
    
    EXPECT_EQ(elf.getType(), "Elf");
    EXPECT_EQ(elf.getName(), "Леголас");
    EXPECT_FLOAT_EQ(elf.getX(), 150.0f);
    EXPECT_FLOAT_EQ(elf.getY(), 250.0f);
    EXPECT_TRUE(elf.isAlive());
}

TEST(NPCTest, RobberCreation) {
    Robber robber("Робин", 200.0f, 300.0f);
    
    EXPECT_EQ(robber.getType(), "Robber");
    EXPECT_EQ(robber.getName(), "Робин");
    EXPECT_FLOAT_EQ(robber.getX(), 200.0f);
    EXPECT_FLOAT_EQ(robber.getY(), 300.0f);
    EXPECT_TRUE(robber.isAlive());
}

TEST(NPCTest, DistanceCalculation) {
    Bear bear("Миша", 0.0f, 0.0f);
    Elf elf("Леголас", 3.0f, 4.0f);
    
    float distance = bear.distanceTo(&elf);
    EXPECT_FLOAT_EQ(distance, 5.0f);
}

TEST(NPCTest, Death) {
    Bear bear("Миша", 100.0f, 100.0f);
    
    EXPECT_TRUE(bear.isAlive());
    bear.die();
    EXPECT_FALSE(bear.isAlive());
}

TEST(NPCTest, AttackRules_BearAttacksElf) {
    Bear bear("Миша", 0.0f, 0.0f);
    Elf elf("Леголас", 0.0f, 0.0f);
    Robber robber("Робин", 0.0f, 0.0f);
    
    EXPECT_TRUE(bear.canAttack(&elf));
    EXPECT_FALSE(bear.canAttack(&robber));
    EXPECT_FALSE(bear.canAttack(&bear));
}

TEST(NPCTest, AttackRules_ElfAttacksRobber) {
    Elf elf("Леголас", 0.0f, 0.0f);
    Robber robber("Робин", 0.0f, 0.0f);
    Bear bear("Миша", 0.0f, 0.0f);
    
    EXPECT_TRUE(elf.canAttack(&robber));
    EXPECT_FALSE(elf.canAttack(&bear));
    EXPECT_FALSE(elf.canAttack(&elf));
}

TEST(NPCTest, AttackRules_RobberAttacksRobber) {
    Robber robber1("Робин", 0.0f, 0.0f);
    Robber robber2("Бандит", 0.0f, 0.0f);
    Elf elf("Леголас", 0.0f, 0.0f);
    Bear bear("Миша", 0.0f, 0.0f);
    
    EXPECT_TRUE(robber1.canAttack(&robber2));
    EXPECT_FALSE(robber1.canAttack(&elf));
    EXPECT_FALSE(robber1.canAttack(&bear));
}

TEST(NPCTest, ActualAttack) {
    Bear bear("Миша", 0.0f, 0.0f);
    Elf elf("Леголас", 0.0f, 0.0f);
    
    EXPECT_TRUE(elf.isAlive());
    bool killed = bear.attack(&elf);
    EXPECT_TRUE(killed);
    EXPECT_FALSE(elf.isAlive());
}

TEST(NPCTest, InvalidAttack) {
    Bear bear("Миша", 0.0f, 0.0f);
    Robber robber("Робин", 0.0f, 0.0f);
    
    EXPECT_TRUE(robber.isAlive());
    bool killed = bear.attack(&robber); 
    EXPECT_FALSE(killed);
    EXPECT_TRUE(robber.isAlive()); 
}