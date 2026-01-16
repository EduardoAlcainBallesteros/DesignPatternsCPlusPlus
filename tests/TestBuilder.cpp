#include "gtest/gtest.h"
#include <memory>
#include "CreationalPatterns/Builder/HtmlBuilder.hpp"
#include "CreationalPatterns/Builder/HtmlElement.hpp"
using HtmlBuilder = DesignPatterns::GoF::CreationalPatterns::Builder::HtmlBuilder;


TEST(Builder, SimpleBuilder) {
	HtmlBuilder htmlBuilder{ "ul" };

	htmlBuilder.addChild("li", "Hello");
	htmlBuilder.addChild("li", "World");
	htmlBuilder.addChild("li", "!");
	std::string ret = htmlBuilder.str();
	//std::cout << htmlBuilder.str() << std::endl;

	std::string expected("<ul>\n  <li>\n    Hello\n  </li>\n  <li>\n    World\n  </li>\n  <li>\n    !\n  </li>\n</ul>\n");

	//std::cout << expected << std::endl;

	EXPECT_EQ(ret, expected);
}


