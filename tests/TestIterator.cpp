#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Iterator/Iterator.hpp"


using StringBinaryTree = DesignPatterns::GoF::BehaviourPatterns::Iterator::BinaryTree<std::string>;
using StringNode = DesignPatterns::GoF::BehaviourPatterns::Iterator::Node<std::string>;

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