#include "gtest/gtest.h"
#include <memory>
#include "CreationalPatterns/Prototype/EmployeeFactory.hpp"
#include "CreationalPatterns/Prototype/Contact.hpp"
#include "CreationalPatterns/Prototype/Address.hpp"


using EmployeeFactory = DesignPatterns::GoF::CreationalPatterns::Prototype::EmployeeFactory;
using Contact = DesignPatterns::GoF::CreationalPatterns::Prototype::Contact;
using Address = DesignPatterns::GoF::CreationalPatterns::Prototype::Address;

// https://www.boost.org/releases/latest/
TEST(Prototype, Serialization) {
    auto john = EmployeeFactory::NewAuxOfficeEmployee("John Doe", 123);
  auto jane = EmployeeFactory::NewMainOfficeEmployee("Jane Doe", 125);

  //std::cout << *john << "\n" << *jane << "\n"; // note the stars here

  EXPECT_EQ(john->getName(), "John Doe");
  EXPECT_EQ(jane->getName(), "Jane Doe");

  EXPECT_EQ(john->getAddress()->getSuite(), 123);
  EXPECT_EQ(jane->getAddress()->getSuite(), 125);

 
  EXPECT_EQ(john->getAddress()->getCity(), "London");
  EXPECT_EQ(jane->getAddress()->getCity(), "London");

 EXPECT_EQ(john->getAddress()->getStreetAddress(), "123B East Dr");
  EXPECT_EQ(jane->getAddress()->getStreetAddress(),"123 East Dr" );
}

