#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "BehaviourPatterns/ChainOfResponsability/ChainOfResponsability.hpp"


using Creature = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::Creature;
using CreatureModifier = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::CreatureModifier;
using IncreaseDefenseModifier = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::IncreaseDefenseModifier;
using DoubleAttackModifier = DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::DoubleAttackModifier;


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

