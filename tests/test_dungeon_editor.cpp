
#include "dungeon_editor.h"
#include <gtest/gtest.h>
#include <fstream>
#include <memory>

TEST(DungeonEditorTest, InitialState)
{
    DungeonEditor editor;

    EXPECT_EQ(editor.getNPCCount(), 0);
    EXPECT_TRUE(editor.getNPCs().empty());
}

TEST(DungeonEditorTest, AddRandomNPCs)
{
    DungeonEditor editor;

    editor.addRandomNPCs();

    EXPECT_EQ(editor.getNPCCount(), 5);
}

TEST(DungeonEditorTest, AddNPCManually)
{
    DungeonEditor editor;

    editor.addNPCManually("Bear", "Миша", 100.0f, 200.0f);
    editor.addNPCManually("Elf", "Леголас", 150.0f, 250.0f);

    EXPECT_EQ(editor.getNPCCount(), 2);

    auto npcs = editor.getNPCs();
    if (npcs.size() > 0)
    {
        EXPECT_EQ(npcs[0]->getType(), "Bear");
        EXPECT_EQ(npcs[0]->getName(), "Миша");
    }
}

TEST(DungeonEditorTest, ClearNPCs)
{
    DungeonEditor editor;

    editor.addRandomNPCs();
    EXPECT_GT(editor.getNPCCount(), 0);

    editor.clearNPCs();
    EXPECT_EQ(editor.getNPCCount(), 0);
}

TEST(DungeonEditorTest, SaveAndLoad)
{
    DungeonEditor editor;

    editor.addNPCManually("Bear", "Миша", 100.0f, 200.0f);
    editor.addNPCManually("Elf", "Леголас", 150.0f, 250.0f);

    editor.saveToFile("test_save.txt");

    std::ifstream checkFile("test_save.txt");
    EXPECT_TRUE(checkFile.is_open());

    std::string line;
    std::getline(checkFile, line);
    std::getline(checkFile, line);
    EXPECT_TRUE(line.find("Bear Миша 100 200") != std::string::npos);

    checkFile.close();

    DungeonEditor editor2;
    editor2.loadFromFile("test_save.txt");

    EXPECT_EQ(editor2.getNPCCount(), 2);

    std::remove("test_save.txt");
}

TEST(DungeonEditorTest, TestBattleMode)
{
    DungeonEditor editor;

    editor.addNPCManually("Bear", "Миша", 0.0f, 0.0f);
    editor.addNPCManually("Elf", "Леголас", 10.0f, 10.0f);
    editor.addNPCManually("Robber", "Робин", 1000.0f, 1000.0f);

    EXPECT_EQ(editor.getNPCCount(), 3);

    editor.testBattleMode(1000.0f);

    EXPECT_LT(editor.getNPCCount(), 3);
}

TEST(DungeonEditorTest, RulesDisplay)
{
    DungeonEditor editor;

    SUCCEED();
}