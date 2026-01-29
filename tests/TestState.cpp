#include "gtest/gtest.h"
#include <array>
#include <vector>
#include <format>
#include "BehaviourPatterns/State/State.hpp"
#include "BehaviourPatterns/State/StateBoost.hpp"


using PhoneState = DesignPatterns::GoF::BehaviourPatterns::State::PhoneState;
using MachineState = DesignPatterns::GoF::BehaviourPatterns::State::MachineState;
using Trigger = DesignPatterns::GoF::BehaviourPatterns::State::Trigger;
//using PhoneStateMachine = DesignPatterns::GoF::BehaviourPatterns::State::PhoneStateMachine;
// Boost States
//using CallDialed = DesignPatterns::GoF::BehaviourPatterns::State::CallDialed;
//using HungUp = DesignPatterns::GoF::BehaviourPatterns::State::HungUp;
//using CallConnected = DesignPatterns::GoF::BehaviourPatterns::State::CallConnected;
//using TakenOffHold = DesignPatterns::GoF::BehaviourPatterns::State::TakenOffHold;
//using LeftMessage = DesignPatterns::GoF::BehaviourPatterns::State::LeftMessage;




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
//constexpr std::array<std::string,5> state_names ={ "off hook", "connecting",  "connected", "on hold",  "destroyed" };
namespace msm = boost::msm;
namespace mpl = boost::mpl;
using namespace msm::front;
constexpr std::array<std::string, 5> state_names = { "off hook", "connecting",  "connected", "on hold",  "destroyed" };


// States
struct  CallDialed {};
struct  HungUp {};
struct  CallConnected {};
struct  PlacedOnHold {};
struct  TakenOffHold {};
struct  LeftMessage {};
struct  PhoneThrownIntoWall {};

            struct  PhoneStateMachine : state_machine_def<PhoneStateMachine>
            {
				// use for a guard in a transition allow the 
                bool angry{ true }; // start with false

                struct OffHook : state<> {};
                struct Connecting : state<>
                {
                    template <class Event, class FSM>
                    void on_entry(Event const& evt, FSM&)
                    {
                        std::cout << "We are connecting..." << std::endl;
                    }
                    // also on_exit
                };
                struct Connected : state<> {};
				// Creates only one and at the beginning
				struct OnHold : state<> {
					OnHold() { std::cout << "ON HOLD" << std::endl; }
				};
                struct PhoneDestroyed : state<> {};
				// Action
                struct PhoneBeingDestroyed
                {
					// EVT Event
					// FSM PhoneStateMachine
					// Source State state where we are
					// TargetState where we go
                    template <class EVT, class FSM, class SourceState, class TargetState>
                    void operator()(EVT const& evt, FSM&, SourceState&, TargetState&)
                    {
                        std::cout << "Phone breaks into a million pieces " << typeid(evt).name() << std::endl;
                    }
                };
				// Guard
                struct CanDestroyPhone
                {
                    template <class EVT, class FSM, class SourceState, class TargetState>
                    bool operator()(EVT const&, FSM& fsm, SourceState&, TargetState&)
                    {
                        return fsm.angry;
                    }
                };

                // start, event, target, action (do the stuff), guard (indicate if we can do the action)
                struct transition_table : mpl::vector <
                    // Current state, trigger, nex state
                    Row<OffHook, CallDialed, Connecting>,
                    Row<Connecting, CallConnected, Connected>,
                    Row<Connected, PlacedOnHold, OnHold>,
                    Row<OnHold, PhoneThrownIntoWall, PhoneDestroyed,
                    PhoneBeingDestroyed, CanDestroyPhone>
                > {
                };

                // starting state
                typedef OffHook initial_state;

                // what happens if there's nowhere to go
                template <class FSM, class Event>
                void no_transition(Event const& e, FSM&, int state)
                {
                    std::cout << "No transition from state " << state_names[state]
                        << " on event " << typeid(e).name() << std::endl;
                }
            };

TEST(State, SimplePhoneBoost) {
	//PhoneStateMachine phoneStateMachine;
	boost::msm::back::state_machine<PhoneStateMachine> phone;
	auto info = [&]() {
		auto i = phone.current_state()[0];
		std::cout << "The phone " << state_names[i] << std::endl;
		};

	info();
	phone.process_event(CallDialed{});
	info();
	phone.process_event(CallConnected{});
	info();
	phone.process_event(PlacedOnHold{});
	info();
	phone.process_event(PhoneThrownIntoWall{});
	info();
	// When the machine state cannot transit we call no_transition
	phone.process_event(CallDialed{});
	info();
}