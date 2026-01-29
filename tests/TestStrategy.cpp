#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Strategy/Strategy.hpp"


using TextProcessor = DesignPatterns::GoF::BehaviourPatterns::Strategy::TextProcessor;
using HtmlListStrategy = DesignPatterns::GoF::BehaviourPatterns::Strategy::HtmlListStrategy;
using MarkdownListStrategy = DesignPatterns::GoF::BehaviourPatterns::Strategy::MarkdownListStrategy;
using TextProcessorMark = DesignPatterns::GoF::BehaviourPatterns::Strategy::TextProcessorExpplicit< MarkdownListStrategy>;

using TextProcessorHtml = DesignPatterns::GoF::BehaviourPatterns::Strategy::TextProcessorExpplicit< HtmlListStrategy>;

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

TEST(Strategy, SimpleStrategyTextProcessTextStatic) {
	TextProcessorHtml texProcessorHtml;
	TextProcessorMark texProcessorMark;
	std::vector<std::string> items{ "Hallo", "Welt","!" };
	texProcessorHtml.appendList(items);
	
	std::string expected = std::format("<ul>\n<li>Hallo</li>\n<li>Welt</li>\n<li>!</li>\n</ul>\n");
	EXPECT_EQ(expected, texProcessorHtml.str());
	
	
	texProcessorMark.appendList(items);
	expected = std::format(" * Hallo\n * Welt\n * !\n");
	EXPECT_EQ(expected, texProcessorMark.str());

}


