#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Interpreter/Interpreter.hpp"


using Token = DesignPatterns::GoF::BehaviourPatterns::Interpreter::Token;
using Lex = DesignPatterns::GoF::BehaviourPatterns::Interpreter::Lex;
using HandmadeParser = DesignPatterns::GoF::BehaviourPatterns::Interpreter::HandmadeParser;

TEST(Interpreter, SimpleTokenTest) {
	std::string input("(13-4)-(12+1)");
	Lex lex;
	for (const auto& token : lex.lex(input)) {

		std::cout << token << std::endl;
	}
	
}

TEST(Interpreter, SimpleTokenParserTest) {
	std::string input("(13-4)-(12+1)");
	Lex lex;
	HandmadeParser parser;
	std::vector<Token> tokens = lex.lex(input);
	for (const auto& token : tokens) {

		std::cout << token << std::endl;
	}
	int result = parser.parse(tokens)->eval();
	
	EXPECT_EQ(result, 4);

}
// Check because it does not work
TEST(Interpreter, SimpleTokenParserComplexTest) {
	std::string input("(13-4)-(12+1)+(10-4)-(10+2)");
	Lex lex;
	HandmadeParser parser;
	std::vector<Token> tokens = lex.lex(input);
	for (const auto& token : tokens) {

		std::cout << token << std::endl;
	}
	int result = parser.parse(tokens)->eval();

	EXPECT_EQ(result, -10);

}

