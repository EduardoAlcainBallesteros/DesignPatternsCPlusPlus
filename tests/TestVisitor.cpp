#include "gtest/gtest.h"
#include <vector>
#include <algorithm>
#include <format>
#include "BehaviourPatterns/Visitor/Visitor.hpp"


using Paragraph = DesignPatterns::GoF::BehaviourPatterns::Visitor::Paragraph;
using ListItem = DesignPatterns::GoF::BehaviourPatterns::Visitor::ListItem;
using Paragraph = DesignPatterns::GoF::BehaviourPatterns::Visitor::Paragraph;
using HtmlVisitor = DesignPatterns::GoF::BehaviourPatterns::Visitor::HtmlVisitor;
//using ListVisitor = DesignPatterns::GoF::BehaviourPatterns::Visitor::ListVisitor;

using Element = DesignPatterns::GoF::BehaviourPatterns::Visitor::Element;

// I have problems with 
class DLL_EXPORTS ListVisitor : std::vector<ListItem>, public Element {
public:
	explicit ListVisitor(const std::initializer_list<value_type>& _Ilist) :std::vector<value_type>(_Ilist) {

	}
};
TEST(Visitor, SimpleVisitorTest) {
	Paragraph p{"Here are some colours"};
	ListItem red{ "Red" };
	ListItem green{ "Green" };
	ListItem blue{ "Blue" };
	HtmlVisitor html;

	

	/*ListVisitor colours{ red, green, blue };*/
	std::vector<Element*> documents{ &p };
	for (const auto& item : documents) {
		item->accept(html);
	}
	std::cout << html.str() << std::endl;
	// with the print in Element we have the problem that we break the open-close responsability principle
	// if we have to implement more ways to print the element differently
	//std::for_each(std::begin(documents), std::end(documents), [&](const Element *elem) {
	//		elem->print()
	//	});
}


