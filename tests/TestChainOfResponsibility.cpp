#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "BehaviourPatterns/ChainOfResponsability/ChainOfResponsability.hpp"


using Creature = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::Creature;
using CreatureModifier = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::CreatureModifier;
using IncreaseDefenseModifier = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::IncreaseDefenseModifier;
using DoubleAttackModifier = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::DoubleAttackModifier;

using CreatureGame = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::CreatureGame;
using CreatureModifierGame = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::CreatureModifierGame;
using Game = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::Game;
using DoubleAttackModifierGame = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::DoubleAttackModifierGame;


TEST(ChainOfResponsability, SimpleTest) {
	Creature goblin{ "Goblin",1,1 };
	CreatureModifier root{ goblin };
	IncreaseDefenseModifier idm { goblin };
	DoubleAttackModifier dam{ goblin };
	DoubleAttackModifier dam2{ goblin };
	std::cout << goblin << std::endl;
	root.add(&dam);
	root.add(&dam2);
	root.add(&idm);
	root.handle();
	std::cout << goblin << std::endl;

	EXPECT_EQ(goblin.getAttack(), 4);
	EXPECT_EQ(goblin.getDefense(), 1);
}

TEST(ChainOfResponsability, SimpleGame) {
	Game game;
	CreatureGame goblin(game, "Goblin", 1, 1 );
	std::cout << goblin << std::endl;
	EXPECT_EQ(goblin.getAttack(), 1);
	EXPECT_EQ(goblin.getDefense(), 1);
	{
		DoubleAttackModifierGame da{ game,goblin };

		std::cout << goblin << std::endl;
		EXPECT_EQ(goblin.getAttack(), 2);
		EXPECT_EQ(goblin.getDefense(), 1);
	}
	EXPECT_EQ(goblin.getAttack(), 1);

}

