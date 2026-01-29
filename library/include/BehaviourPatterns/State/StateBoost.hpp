#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <map>
#include "IDesignPatternsLibrayDll.hpp"
// https://www.boost.org/doc/libs/latest/doc/antora/msm/index.html
// backend
#include <boost/msm/back/state_machine.hpp>
// front end
#include <boost/msm/front/state_machine_def.hpp>
#include <boost/msm/front/functor_row.hpp>
namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace State {
				namespace msm = boost::msm;
				namespace mpl = boost::mpl;
				using namespace msm::front;

    //            constexpr std::array<std::string, 5> state_names = { "off hook", "connecting",  "connected", "on hold",  "destroyed" };
				//
				//// States
				//class DLL_EXPORTS CallDialed {public:};
				//class DLL_EXPORTS HungUp {};
				//class DLL_EXPORTS CallConnected {};
				//class DLL_EXPORTS PlacedOnHold {};
				//class DLL_EXPORTS TakenOffHold {};
				//class DLL_EXPORTS LeftMessage {};
				//class DLL_EXPORTS PhoneThrownIntoWall {};

    //            class DLL_EXPORTS PhoneStateMachine : state_machine_def<PhoneStateMachine>
    //            {
    //            public:
    //                bool angry{ true }; // start with false

    //                struct OffHook : state<> {};
    //                struct Connecting : state<>
    //                {
    //                    template <class Event, class FSM>
    //                    void on_entry(Event const& evt, FSM&)
    //                    {
    //                        std::cout << "We are connecting..." << std::endl;
    //                    }
    //                    // also on_exit
    //                };
    //                struct Connected : state<> {};
    //                struct OnHold : state<> {};
    //                struct PhoneDestroyed : state<> {};

    //                struct PhoneBeingDestroyed
    //                {
    //                    template <class EVT, class FSM, class SourceState, class TargetState>
    //                    void operator()(EVT const&, FSM&, SourceState&, TargetState&)
    //                    {
    //                        std::cout << "Phone breaks into a million pieces" << std::endl;
    //                    }
    //                };

    //                struct CanDestroyPhone
    //                {
    //                    template <class EVT, class FSM, class SourceState, class TargetState>
    //                    bool operator()(EVT const&, FSM& fsm, SourceState&, TargetState&)
    //                    {
    //                        return fsm.angry;
    //                    }
    //                };

    //                // start, event, target, action, guard
    //                struct transition_table : mpl::vector <
    //                    // Current state, trigger, nex state
    //                    Row<OffHook, CallDialed, Connecting>,
    //                    Row<Connecting, CallConnected, Connected>,
    //                    Row<Connected, PlacedOnHold, OnHold>,
    //                    Row<OnHold, PhoneThrownIntoWall, PhoneDestroyed,
    //                    PhoneBeingDestroyed, CanDestroyPhone>
    //                > {
    //                };

    //                // starting state
    //                typedef OffHook initial_state;

    //                // what happens if there's nowhere to go
    //                template <class FSM, class Event>
    //                void no_transition(Event const& e, FSM&, int state)
    //                {
    //                    std::cout << "No transition from state " << state_names[state]
    //                        << " on event " << typeid(e).name() << std::endl;
    //                }
    //            };



				
			}
		}
	}
}

