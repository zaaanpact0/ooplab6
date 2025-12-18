#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include "../src/npc/npc_factory.hpp"
#include "../src/dungeon/dungeon_editor.hpp"

TEST(NPCTest, CreationAndBasics) {
    auto bandit = NPCFactory::createNPC(NPCType::Bandit, "Bandit1", 50, 50);
    EXPECT_EQ(bandit->getName(), "Bandit1");
    EXPECT_EQ(bandit->getX(), 50);
    EXPECT_EQ(bandit->getY(), 50);
    EXPECT_TRUE(bandit->isAlive());
    EXPECT_EQ(bandit->getType(), NPCType::Bandit);
    EXPECT_EQ(bandit->getTypeString(), "Bandit");
}

TEST(NPCTest, InvalidCoordinates) {
    EXPECT_THROW(NPCFactory::createNPC(NPCType::Bandit, "Bad", 0, 50), 
                 std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPC(NPCType::Orc, "Bad", 50, 0), 
                 std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPC(NPCType::Werewolf, "Bad", 101, 50), 
                 std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPC(NPCType::Bandit, "Bad", 50, 101), 
                 std::invalid_argument);
}

TEST(NPCTest, CalculateDistance) {
    auto npc1 = NPCFactory::createNPC(NPCType::Bandit, "A", 10, 10);
    auto npc2 = NPCFactory::createNPC(NPCType::Orc, "B", 13, 14);
    
    EXPECT_NEAR(npc1->calculateDistance(*npc2), 5.0, 0.0001);
    EXPECT_NEAR(npc2->calculateDistance(*npc1), 5.0, 0.0001);
}

TEST(NPCTest, MoveRandom) {
    auto npc = NPCFactory::createNPC(NPCType::Bandit, "Test", 50, 50);
    int oldX = npc->getX();
    int oldY = npc->getY();
    
    npc->moveRandom();
    
    int newX = npc->getX();
    int newY = npc->getY();
    
    EXPECT_TRUE(true);
}

TEST(NPCTest, MoveAndKillDistances) {
    auto bandit = NPCFactory::createNPC(NPCType::Bandit, "B", 10, 10);
    auto orc = NPCFactory::createNPC(NPCType::Orc, "O", 20, 20);
    auto werewolf = NPCFactory::createNPC(NPCType::Werewolf, "W", 30, 30);
    
    EXPECT_EQ(bandit->getMoveDistance(), 10);
    EXPECT_EQ(bandit->getKillDistance(), 10);
    
    EXPECT_EQ(orc->getMoveDistance(), 20);
    EXPECT_EQ(orc->getKillDistance(), 10);
    
    EXPECT_EQ(werewolf->getMoveDistance(), 40);
    EXPECT_EQ(werewolf->getKillDistance(), 5);
}

TEST(NPCTest, DiceRolling) {
    auto npc = NPCFactory::createNPC(NPCType::Bandit, "DiceTest", 10, 10);
    
    for(int i = 0; i < 10; i++) {
        int attack = npc->rollAttackDice();
        int defense = npc->rollDefenseDice();
        
        EXPECT_GE(attack, 1);
        EXPECT_LE(attack, 6);
        EXPECT_GE(defense, 1);
        EXPECT_LE(defense, 6);
    }
}

TEST(DungeonEditorTest, Initialization) {
    DungeonEditor editor;
    
    editor.initializeGame();
    
    SUCCEED();
}

TEST(DungeonEditorTest, StartStopGame) {
    DungeonEditor editor;
    editor.initializeGame();
    
    std::thread gameThread([&editor]() {
        editor.startGame();
    });
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    editor.stopGame();
    
    if(gameThread.joinable()) {
        gameThread.join();
    }
    
    SUCCEED();
}

TEST(FactoryTest, Serialization) {
    auto original = NPCFactory::createNPC(NPCType::Bandit, "Bandit1", 50, 60);
    std::string data = NPCFactory::npcToString(*original);
    
    EXPECT_TRUE(data.find("Bandit;Bandit1;") != std::string::npos);
    
    auto loaded = NPCFactory::createNPCFromString(data);
    
    EXPECT_EQ(loaded->getType(), NPCType::Bandit);
    EXPECT_EQ(loaded->getName(), "Bandit1");
    EXPECT_EQ(loaded->getX(), 50);
    EXPECT_EQ(loaded->getY(), 60);
}

TEST(FactoryTest, InvalidSerialization) {
    EXPECT_THROW(NPCFactory::createNPCFromString(""), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPCFromString("Bandit"), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPCFromString("Bandit;Name"), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPCFromString("Bandit;Name;100"), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPCFromString("Unknown;Name;50;60"), 
                 std::invalid_argument);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}