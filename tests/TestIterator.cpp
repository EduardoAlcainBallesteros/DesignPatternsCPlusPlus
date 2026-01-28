#include "gtest/gtest.h"
#include <vector>
#include <algorithm>
#include <format>
#include "BehaviourPatterns/Iterator/Iterator.hpp"
#include "BehaviourPatterns/Iterator/IteratorBoostFacade.hpp"
#include <boost/iterator/iterator_facade.hpp>

using StringBinaryTree = DesignPatterns::GoF::BehaviourPatterns::Iterator::BinaryTree<std::string>;
using StringNode = DesignPatterns::GoF::BehaviourPatterns::Iterator::Node<std::string>;

using NodeList = DesignPatterns::GoF::BehaviourPatterns::Iterator::NodeList;

TEST(Iterator, NumbersTree4Levels) {
	std::stringstream ss;
	// Create binary tree
   //       1
   //      /  \
   //     2    3
   //    / \  / \
   //   4   5 7  6
   //    \    /
   //     11 23

	StringBinaryTree numbersTree{ "1" };
	StringNode* element2 = numbersTree.addElementLeft("2");
	StringNode* element3 = numbersTree.addElementRight("3");

	StringNode* element4 = numbersTree.addElementLeft("4", element2);
	StringNode* element5 = numbersTree.addElementRight("5", element2);

	StringNode* element7 = numbersTree.addElementLeft("7", element3);
	StringNode* element6 = numbersTree.addElementRight("6", element3);

	StringNode* element11 = numbersTree.addElementRight("11", element4);
	StringNode* element23 = numbersTree.addElementLeft("23", element7);
	std::string expected("1 2 4 11 5 3 7 23 6 ");
	for (auto& elem : numbersTree) {
		//std::cout << elem.getValue() << std::endl;;
		ss << elem.getValue() << " ";
	}
	EXPECT_EQ(expected, ss.str());
	
}


TEST(Iterator, NumbersTree6Levels) {
	std::stringstream ss;
	// Create binary tree
   //       1
   //      /  \
   //     2    3
   //    / \  / \
   //   4   5 7  6
   //    \    /
   //     11 23
   //          \
   //           25
   //             \
   //              26

	StringBinaryTree numbersTree{ "1" };
	StringNode* element2 = numbersTree.addElementLeft("2");
	StringNode* element3 = numbersTree.addElementRight("3");

	StringNode* element4 = numbersTree.addElementLeft("4", element2);
	StringNode* element5 = numbersTree.addElementRight("5", element2);

	StringNode* element7 = numbersTree.addElementLeft("7", element3);
	StringNode* element6 = numbersTree.addElementRight("6", element3);

	StringNode* element11 = numbersTree.addElementRight("11", element4);
	StringNode* element23 = numbersTree.addElementLeft("23", element7);

	StringNode* element25 = numbersTree.addElementRight("25", element23);
	StringNode* element26 = numbersTree.addElementRight("26", element25);
	std::string expected("1 2 4 11 5 3 7 23 25 26 6 ");
	for (auto& elem : numbersTree) {
		//std::cout << elem.getValue() << std::endl;;
		ss << elem.getValue() << " ";
	}
	EXPECT_EQ(expected, ss.str());

}

struct ListIterator : boost::iterator_facade<ListIterator,
	NodeList, boost::forward_traversal_tag>
{
	NodeList* current = nullptr;


	ListIterator()
	{
	}

	explicit ListIterator(NodeList* const current)
		: current(current)
	{
	}

private:
	friend class boost::iterator_core_access;

	void increment() { current = current->m_next; }

	bool equal(const ListIterator& other) const
	{
		return other.current == current;
	};

	NodeList& dereference() const
	{
		return *current;
	}
};

TEST(Iterator, IteratorFacadeBoost) {
	NodeList nodeRoot{ "root" };
	std::stringstream ssNormal;
	std::stringstream ssBoost;
	NodeList node2{ "2", &nodeRoot };
	std::string expected("1 2 4 11 5 3 7 23 25 26 6 ");
	NodeList *nodeAux = &nodeRoot;
	while (nodeAux != nullptr) {
		//std::cout << " while " << nodeAux->m_value << std::endl;
		ssNormal << nodeAux->m_value << " ";
		nodeAux = nodeAux->m_next;
	}

	std::for_each(ListIterator{ &nodeRoot }, ListIterator{}, [&ssBoost](const NodeList& n) {
		ssBoost << n.m_value << " ";
		});
	
	EXPECT_EQ(ssBoost.str(), ssNormal.str());

}