#include "gtest/gtest.h"
#include <memory>
#include "CreationalPatterns/Builder/HtmlBuilder.hpp"
#include "CreationalPatterns/Builder/HtmlElement.hpp"
#include "CreationalPatterns/Builder/StringBuilder.hpp"
#include "CreationalPatterns/Builder/Person.hpp"
#include "CreationalPatterns/Builder/PersonBuilder.hpp"
#include "CreationalPatterns/Builder/PersonAddressBuilder.hpp"
#include "CreationalPatterns/Builder/PersonJobBuilder.hpp"

using HtmlBuilder = DesignPatterns::GoF::CreationalPatterns::Builder::HtmlBuilder;
using StringBuilder = DesignPatterns::GoF::CreationalPatterns::Builder::StringBuilder;
using Person = DesignPatterns::GoF::CreationalPatterns::Builder::Person;
//using PersonBuilder = DesignPatterns::GoF::CreationalPatterns::Builder::PersonBuilder;
using PersonAddressBuilder = DesignPatterns::GoF::CreationalPatterns::Builder::PersonAddressBuilder;
using PersonJobBuilder = DesignPatterns::GoF::CreationalPatterns::Builder::PersonJobBuilder;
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

TEST(Builder, TestSimpleStringBuilder) {
	StringBuilder sb(20);

	sb.Append("Hello ").Append("World").Append("!");

	std::string expected("Hello World!");

	EXPECT_EQ(expected, sb.ToString());

}

TEST(Builder, TestBuilderComposite) {


	Person p = Person::create().lives().at("123 London Road").with_postcode("SW1 1GB").in("London")
		.works().at("PragmaSoft").as_a("Consultant").earning(10e6);
	
	EXPECT_EQ(p.getAnualIncome(), 10e6);
	EXPECT_EQ(p.getCompanyName(), "PragmaSoft");
	EXPECT_EQ(p.getStreetAddress(), "123 London Road");
	EXPECT_EQ(p.getPosition(), "Consultant");
	EXPECT_EQ(p.getPostCode(), "SW1 1GB");
	EXPECT_EQ(p.getCity(), "London");

	/*std::string expected("Hello World!");

	EXPECT_EQ(expected, sb.ToString());*/

}





