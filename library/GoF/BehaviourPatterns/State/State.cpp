#include "BehaviourPatterns/State/State.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace State {
				MachineState::MachineState() : m_currentState{ PhoneState::State::OffHook }
				{
					// OffHook,	Connecting, Connected, 		OnHold
					m_rules[PhoneState::State::OffHook] = { std::pair{ Trigger::TriggerEvent::CallDialed,PhoneState::State::Connecting } };

					m_rules[PhoneState::State::Connecting] = { std::pair{ Trigger::TriggerEvent::Hungup,PhoneState::State::OffHook } , 
					std::pair{ Trigger::TriggerEvent::Callconnected,PhoneState::State::Connected } };

					m_rules[PhoneState::State::Connected] = { std::pair{ Trigger::TriggerEvent::LeftMessage,PhoneState::State::OffHook } ,
					std::pair{ Trigger::TriggerEvent::Hungup,PhoneState::State::OffHook },
					std::pair{ Trigger::TriggerEvent::PlaceOnHold,PhoneState::State::OnHold } };


					m_rules[PhoneState::State::OnHold] = { 
					std::pair{ Trigger::TriggerEvent::TakenOffHold,PhoneState::State::Connected },
					std::pair{ Trigger::TriggerEvent::Hungup,PhoneState::State::OffHook } };
				}
				const MachineState::TransactionTable& MachineState::getTransactionTable() const
				{
					return m_rules;
				}
				const PhoneState::State& MachineState::getCurrentState() const
				{
					return m_currentState;
				}
				bool MachineState::transistState(int input)
				{
					if (input < m_rules[m_currentState].size() && input >= 0) {
						m_currentState = m_rules[m_currentState][input].second;
						return true;
					}
					
					return false;
					
					
				}
			}
		}
	}
}


