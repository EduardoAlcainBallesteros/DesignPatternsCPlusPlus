#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/State/State.hpp"


using PhoneState = DesignPatterns::GoF::BehaviourPatterns::State::PhoneState;
using MachineState = DesignPatterns::GoF::BehaviourPatterns::State::MachineState;
using Trigger = DesignPatterns::GoF::BehaviourPatterns::State::Trigger;

TEST(State, SimplePhoneStateInteractive) {
	
	MachineState phoneSimulation;
	const std::map < PhoneState::State, std::vector<std::pair<Trigger::TriggerEvent, PhoneState::State>>> rules = phoneSimulation.getTransactionTable();
	while (true) {
		std::cout << "The phone is currently " << phoneSimulation.getCurrentState() << std::endl;
		std::cout << "Select a trigger" << std::endl;
		int i = 0;
		//rules[phoneSimulation.getCurrentState()];
		// Using at because it is a constant value
		for (auto& item : rules.at(phoneSimulation.getCurrentState())) {
			std::cout << "i:" << i++ << " " << item.first << " " << item.second << std::endl;
		}
		int input;
		std::cin >> input;
		if (!phoneSimulation.transistState(input)) {
			std::cerr << "Error the input should be [0," << rules.at(phoneSimulation.getCurrentState()).size() - 1 << "]" << std::endl;
		}
			
		/*if (input > rules[phoneSimulation.getCurrentState()].size() || input < 0) {
			std::cerr << "Error the input should be [0," << rules[phoneSimulation.getCurrentState()].size() - 1 << "]" << std::endl;
		}
		else {
			 rules[phoneSimulation.getCurrentState()][input].second;
		}*/

	}

	
	
}

TEST(State, SimplePhoneStateCheckStates) {

	MachineState phoneSimulation;
	const std::map < PhoneState::State, std::vector<std::pair<Trigger::TriggerEvent, PhoneState::State>>> rules = phoneSimulation.getTransactionTable();
	EXPECT_EQ(phoneSimulation.getCurrentState(), PhoneState::State::OffHook);
	// Check States Existance OffHook, Connecting, Connected, OnHold,
	EXPECT_TRUE(rules.find(PhoneState::State::OffHook) != std::end(rules));
	EXPECT_TRUE(rules.find(PhoneState::State::Connecting) != std::end(rules));
	EXPECT_TRUE(rules.find(PhoneState::State::Connected) != std::end(rules));
	EXPECT_TRUE(rules.find(PhoneState::State::OnHold) != std::end(rules));

	// Check States Trigger list count Existance OffHook, Connecting, Connected, OnHold,
	EXPECT_EQ(rules.at(PhoneState::State::OffHook).size(), 1);
	EXPECT_EQ(rules.at(PhoneState::State::Connecting).size(),2);
	EXPECT_EQ(rules.at(PhoneState::State::Connected).size(),3);
	EXPECT_EQ(rules.at(PhoneState::State::OnHold).size(), 2);

	// Check States Trigger list transition
	EXPECT_EQ(rules.at(PhoneState::State::OffHook)[0].first, Trigger::TriggerEvent::CallDialed);
	EXPECT_EQ(rules.at(PhoneState::State::OffHook)[0].second, PhoneState::State::Connecting);
	
	EXPECT_EQ(rules.at(PhoneState::State::Connecting)[0].first, Trigger::TriggerEvent::Hungup);
	EXPECT_EQ(rules.at(PhoneState::State::Connecting)[0].second, PhoneState::State::OffHook);
	EXPECT_EQ(rules.at(PhoneState::State::Connecting)[1].first, Trigger::TriggerEvent::Callconnected);
	EXPECT_EQ(rules.at(PhoneState::State::Connecting)[1].second, PhoneState::State::Connected);

	EXPECT_EQ(rules.at(PhoneState::State::Connected)[0].first, Trigger::TriggerEvent::LeftMessage);
	EXPECT_EQ(rules.at(PhoneState::State::Connected)[0].second, PhoneState::State::OffHook);
	EXPECT_EQ(rules.at(PhoneState::State::Connected)[1].first, Trigger::TriggerEvent::Hungup);
	EXPECT_EQ(rules.at(PhoneState::State::Connected)[1].second, PhoneState::State::OffHook);
	EXPECT_EQ(rules.at(PhoneState::State::Connected)[2].first, Trigger::TriggerEvent::PlaceOnHold);
	EXPECT_EQ(rules.at(PhoneState::State::Connected)[2].second, PhoneState::State::OnHold);

	EXPECT_EQ(rules.at(PhoneState::State::OnHold)[0].first, Trigger::TriggerEvent::TakenOffHold);
	EXPECT_EQ(rules.at(PhoneState::State::OnHold)[0].second, PhoneState::State::Connected);
	EXPECT_EQ(rules.at(PhoneState::State::OnHold)[1].first, Trigger::TriggerEvent::Hungup);
	EXPECT_EQ(rules.at(PhoneState::State::OnHold)[1].second, PhoneState::State::OffHook);
}

TEST(State, SimplePhoneCheckTransistState) {

	MachineState phoneSimulation;
	ASSERT_TRUE(phoneSimulation.transistState(0));
	ASSERT_EQ(phoneSimulation.getCurrentState(), PhoneState::State::Connecting);

	ASSERT_TRUE(phoneSimulation.transistState(1));
	ASSERT_EQ(phoneSimulation.getCurrentState(), PhoneState::State::Connected);

	ASSERT_TRUE(phoneSimulation.transistState(2));
	ASSERT_EQ(phoneSimulation.getCurrentState(), PhoneState::State::OnHold);

	ASSERT_TRUE(phoneSimulation.transistState(0));
	ASSERT_EQ(phoneSimulation.getCurrentState(), PhoneState::State::Connected);

}