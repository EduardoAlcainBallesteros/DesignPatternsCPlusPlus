#include "gtest/gtest.h"
#include <vector>
#include <array>
#include <format>
#include "Maths.h"
#include "BehaviourPatterns/Observer/Observer.hpp"


using ObservablePerson = DesignPatterns::GoF::BehaviourPatterns::Observer::ObservablePerson;
using ConsoleListener = DesignPatterns::GoF::BehaviourPatterns::Observer::ConsoleListener;
using PersonListener = DesignPatterns::GoF::BehaviourPatterns::Observer::PersonListener;


TEST(Observer, SimpleObservableTest) {
	ObservablePerson op{ "Eduardo",13 };
	int newAge = 16;
	std::shared_ptr< PersonListener>  cl = std::make_shared<ConsoleListener>();
	std::shared_ptr< PersonListener>  cl2 = std::make_shared<ConsoleListener>();

	op.subscribe(cl.get());
	op.subscribe(cl2.get());



	
	op.setAge(newAge);


	EXPECT_EQ(boost::any_cast<int>(cl->getLastUpdated()), newAge);
	EXPECT_EQ(boost::any_cast<int>(cl2->getLastUpdated()), newAge);
	
}

TEST(Observer, SimpleObservableTestPreventTwoSubscriptions) {
	ObservablePerson op{ "Eduardo",13 };
	int newAge = 16;
	std::shared_ptr< PersonListener>  cl = std::make_shared<ConsoleListener>();
	std::shared_ptr< PersonListener>  cl2 = std::make_shared<ConsoleListener>();

	op.subscribe(cl.get());
	op.subscribe(cl.get());

	op.setAge(newAge);

	std::cout << "SimpleObservableTestPreventTwoSubscriptions:" << cl->getLastUpdated().type().name() << std::endl;
	EXPECT_EQ(boost::any_cast<int>(cl->getLastUpdated()), newAge);
	

}

TEST(Observer, SimpleObservableTestThreads) {
	ObservablePerson op{ "Eduardo",13 };
	int newAge = 0;
	std::shared_ptr< PersonListener>  cl = std::make_shared<ConsoleListener>("AAA");
	std::shared_ptr< PersonListener>  cl2 = std::make_shared<ConsoleListener>("BBB");

	op.subscribe(cl.get());
	op.subscribe(cl2.get());

	op.setAge(newAge);

	std::cout << "SimpleObservableTestThreads:" << cl->getLastUpdated().type().name() << std::endl;
	EXPECT_EQ(boost::any_cast<int>(cl->getLastUpdated()), newAge);

	std::cout << "Start Threads" << std::endl;
	constexpr int numTh = 10;
	
	MathFunctions::MathUtils mathUtils;
	std::array<int, numTh> timeToSleep;
	mathUtils.random_range(std::begin(timeToSleep), std::end(timeToSleep), 1, 11);

	auto writeInTheLog = [&](int i) {

		
		std::cout << "Time To sleep " << timeToSleep[i] << " for i=" << i << std::endl;
		op.setAge(newAge + i);
		std::this_thread::sleep_for(std::chrono::seconds(timeToSleep[i]));
		/*EXPECT_EQ(boost::any_cast<int>(cl->getLastUpdated()), newAge+i);
		EXPECT_EQ(boost::any_cast<int>(cl2->getLastUpdated()), newAge+i);*/
		};

	//

	std::array<std::jthread, numTh> threads;
	for (int i = 0; i < numTh; ++i) {
		std::jthread setAgeThread(writeInTheLog, i);
		threads[i] = std::move(setAgeThread);
	}

	std::cout << "waiting for setAgeThread to finish..." << std::endl;
	// Wait for all threads to finish
	std::for_each(std::begin(threads), std::end(threads), [](std::jthread& t) {
		t.join();
		});
	EXPECT_EQ(cl->getCalls(), numTh);
	EXPECT_EQ(cl2->getCalls(), numTh);

}
