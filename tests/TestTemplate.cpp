#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Template/Template.hpp"


using Chess = DesignPatterns::GoF::BehaviourPatterns::Template::Chess;

TEST(Template, SimpleTemplateTest) {
	Chess chess;
	chess.run();
	
}
