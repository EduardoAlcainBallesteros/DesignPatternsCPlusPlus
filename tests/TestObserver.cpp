#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Observer/Observer.hpp"


using ObservablePerson = DesignPatterns::GoF::BehaviourPatterns::Observer::ObservablePerson;
using ConsoleListener = DesignPatterns::GoF::BehaviourPatterns::Observer::ConsoleListener;
using PersonListener = DesignPatterns::GoF::BehaviourPatterns::Observer::PersonListener;


TEST(Observer, SimpleObservableTest) {
	ObservablePerson op{ "Eduardo",43 };
	int newAge = 44;
	std::shared_ptr< PersonListener>  cl = std::make_shared<ConsoleListener>();
	std::shared_ptr< PersonListener>  cl2 = std::make_shared<ConsoleListener>();

	op.subscribe(cl.get());
	op.subscribe(cl2.get());



	
	op.setAge(newAge);


	EXPECT_EQ(boost::any_cast<int>(cl->getLastUpdated()), newAge);
	EXPECT_EQ(boost::any_cast<int>(cl2->getLastUpdated()), newAge);
	
}
