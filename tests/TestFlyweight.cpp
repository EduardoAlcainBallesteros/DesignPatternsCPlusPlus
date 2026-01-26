#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Flyweight/Flyweight.hpp"


using User = DesignPatterns::GoF::StructuralPatterns::Flyweight::User;





TEST(Flyweight, SimpleTest) {
	
	User user1{ "John", "Doe" };
	User user2{ "Jane", "Doe" };

	std::cout << user1 << std::endl;
	std::cout << user2 << std::endl;

	EXPECT_EQ(user1.getLastName(), user2.getLastName());

}
