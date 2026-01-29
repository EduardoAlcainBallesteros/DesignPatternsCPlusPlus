#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Strategy/Strategy.hpp"


using TextProcessor = DesignPatterns::GoF::BehaviourPatterns::Strategy::TextProcessor;

TEST(Strategy, SimpleStrategyTextProcessTextHtml) {
	TextProcessor texProcessor;
	texProcessor.setOutputFormat(DesignPatterns::GoF::BehaviourPatterns::Strategy::Outputformat::Html);
	texProcessor.appendList({ "Hallo", "Welt","!" });
	std::cout << texProcessor.str() << std::endl;
	std::string expected = std::format("<ul>\n<li>Hallo</li>\n<li>Welt</li>\n<li>!</li>\n</ul>\n");
	EXPECT_EQ(expected, texProcessor.str() );
	
}

TEST(Strategy, SimpleStrategyTextProcessTextMarkDown) {
	TextProcessor texProcessor;
	texProcessor.setOutputFormat(DesignPatterns::GoF::BehaviourPatterns::Strategy::Outputformat::Markdown);
	texProcessor.appendList({ "Hallo", "Welt","!" });
	std::cout << texProcessor.str() << std::endl;
	std::string expected = std::format(" * Hallo\n * Welt\n * !\n");
	EXPECT_EQ(expected, texProcessor.str());

}

TEST(Strategy, SimpleStrategyTextProcessTextCombined) {
	TextProcessor texProcessor;
	texProcessor.setOutputFormat(DesignPatterns::GoF::BehaviourPatterns::Strategy::Outputformat::Markdown);
	std::vector<std::string> items { "Hallo", "Welt","!" };
	texProcessor.appendList(items);
	std::cout << texProcessor.str() << std::endl;
	std::string expected = std::format(" * Hallo\n * Welt\n * !\n");
	EXPECT_EQ(expected, texProcessor.str());
	texProcessor.clear();
	texProcessor.setOutputFormat(DesignPatterns::GoF::BehaviourPatterns::Strategy::Outputformat::Html);
	texProcessor.appendList(items);
	expected = std::format("<ul>\n<li>Hallo</li>\n<li>Welt</li>\n<li>!</li>\n</ul>\n");
	EXPECT_EQ(expected, texProcessor.str());

}


