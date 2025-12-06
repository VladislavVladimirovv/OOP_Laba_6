#include "factory.h"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <fstream>

TEST(FactoryTest, CreateBear) {
    auto bear = NPCFactory::createNPC("Bear", "Миша", 100.0f, 200.0f);
    
    EXPECT_NE(bear, nullptr);
    EXPECT_EQ(bear->getType(), "Bear");
    EXPECT_EQ(bear->getName(), "Миша");
    EXPECT_FLOAT_EQ(bear->getX(), 100.0f);
    EXPECT_FLOAT_EQ(bear->getY(), 200.0f);
}

TEST(FactoryTest, CreateElf) {
    auto elf = NPCFactory::createNPC("Elf", "Леголас", 150.0f, 250.0f);
    
    EXPECT_NE(elf, nullptr);
    EXPECT_EQ(elf->getType(), "Elf");
    EXPECT_EQ(elf->getName(), "Леголас");
    EXPECT_FLOAT_EQ(elf->getX(), 150.0f);
    EXPECT_FLOAT_EQ(elf->getY(), 250.0f);
}

TEST(FactoryTest, CreateRobber) {
    auto robber = NPCFactory::createNPC("Robber", "Робин", 200.0f, 300.0f);
    
    EXPECT_NE(robber, nullptr);
    EXPECT_EQ(robber->getType(), "Robber");
    EXPECT_EQ(robber->getName(), "Робин");
    EXPECT_FLOAT_EQ(robber->getX(), 200.0f);
    EXPECT_FLOAT_EQ(robber->getY(), 300.0f);
}

TEST(FactoryTest, InvalidType) {
    auto npc = NPCFactory::createNPC("Invalid", "Тест", 0.0f, 0.0f);
    
    EXPECT_EQ(npc, nullptr);
}

TEST(FactoryTest, LoadFromFile) {
    std::ofstream outFile("test_temp.txt");
    outFile << "Bear Миша 100.0 200.0\n";
    outFile.close();
    
    std::ifstream inFile("test_temp.txt");
    auto npc = NPCFactory::loadFromFile(inFile);
    inFile.close();
    
    EXPECT_NE(npc, nullptr);
    EXPECT_EQ(npc->getType(), "Bear");
    EXPECT_EQ(npc->getName(), "Миша");
    EXPECT_FLOAT_EQ(npc->getX(), 100.0f);
    EXPECT_FLOAT_EQ(npc->getY(), 200.0f);
    
    std::remove("test_temp.txt");
}

TEST(FactoryTest, LoadMultipleFromFile) {
    std::ofstream outFile("test_temp2.txt");
    outFile << "Bear Миша 100.0 200.0\n";
    outFile << "Elf Леголас 150.0 250.0\n";
    outFile << "Robber Робин 200.0 300.0\n";
    outFile.close();
    
    std::ifstream inFile("test_temp2.txt");
    
    auto bear = NPCFactory::loadFromFile(inFile);
    EXPECT_NE(bear, nullptr);
    EXPECT_EQ(bear->getType(), "Bear");
    
    auto elf = NPCFactory::loadFromFile(inFile);
    EXPECT_NE(elf, nullptr);
    EXPECT_EQ(elf->getType(), "Elf");
    
    auto robber = NPCFactory::loadFromFile(inFile);
    EXPECT_NE(robber, nullptr);
    EXPECT_EQ(robber->getType(), "Robber");
    
    inFile.close();
    
    std::remove("test_temp2.txt");
}

TEST(FactoryTest, SaveNPC) {
    auto bear = NPCFactory::createNPC("Bear", "Миша", 100.5f, 200.5f);
    
    std::ofstream file("test_save.txt");
    bear->save(file);
    file.close();
    
    std::ifstream checkFile("test_save.txt");
    std::string line;
    std::getline(checkFile, line);
    checkFile.close();
    
    EXPECT_EQ(line, "Bear Миша 100.5 200.5");
    
    std::remove("test_save.txt");
}

TEST(FactoryTest, SaveAndLoadConsistency) {
    auto original = NPCFactory::createNPC("Elf", "Леголас", 123.45f, 678.90f);
    
    std::ofstream outFile("test_consistency.txt");
    original->save(outFile);
    outFile.close();
    
    std::ifstream inFile("test_consistency.txt");
    auto loaded = NPCFactory::loadFromFile(inFile);
    inFile.close();
    
    EXPECT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->getType(), "Elf");
    EXPECT_EQ(loaded->getName(), "Леголас");
    EXPECT_FLOAT_EQ(loaded->getX(), 123.45f);
    EXPECT_FLOAT_EQ(loaded->getY(), 678.90f);
    
    std::remove("test_consistency.txt");
}