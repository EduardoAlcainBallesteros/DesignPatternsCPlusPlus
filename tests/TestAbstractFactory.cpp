#include "gtest/gtest.h"
#include <memory>
#include <iostream>

#include "CreationalPatterns/AbstractFactory/HotDrink.hpp"
#include "CreationalPatterns/AbstractFactory/DrinkFactory.hpp"

using HotDrink = DesignPatterns::GoF::CreationalPatterns::AbstractFactory::HotDrink;

using DrinkFactory = DesignPatterns::GoF::CreationalPatterns::AbstractFactory::DrinkFactory;

TEST(AbstractFactory, DrinkFactory) {
	DrinkFactory df;

	std::unique_ptr<HotDrink> coffee = df.makeDrink("coffee", 100);
	std::unique_ptr<HotDrink> tea = df.makeDrink("tea", 200);

	EXPECT_EQ(tea->serve(), "Take tea bag, boil water, pour 200 ml, add some lemon");
	EXPECT_EQ(coffee->serve(), "Grind some bean, boild water, pour 100 ml");
}