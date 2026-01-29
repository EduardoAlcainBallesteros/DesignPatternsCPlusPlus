#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <map>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace State {
				class DLL_EXPORTS PhoneState{
				public:
					enum class State {
						OffHook,
						Connecting,
						Connected,
						OnHold,
					
					};

					friend std::ostream& operator<<(std::ostream& os, const State& state) {
						switch (state)
						{
						case PhoneState::State::OffHook:
							os << "OffHook";
							break;
						case PhoneState::State::Connecting:
							os << "Connecting";
							break;
						case PhoneState::State::Connected:
							os << "Connected";
							break;
						case PhoneState::State::OnHold:
							os << "OnHold";
							break;

						default:
							break;
						}
						return os;
					}
				
				};
				

				class DLL_EXPORTS Trigger {
				public:
					enum class TriggerEvent {
						CallDialed,
						Hungup,
						Callconnected,
						PlaceOnHold,
						TakenOffHold,
						LeftMessage
					};

					friend std::ostream& operator<<(std::ostream& os, const TriggerEvent& state) {
						switch (state)
						{
						case Trigger::TriggerEvent::CallDialed:
							os << "CallDialed";
							break;
						case Trigger::TriggerEvent::Hungup:
							os << "Hungup";
							break;
						case Trigger::TriggerEvent::Callconnected:
							os << "Callconnected";
							break;
						case Trigger::TriggerEvent::PlaceOnHold:
							os << "PlaceOnHold";
							break;
						case Trigger::TriggerEvent::TakenOffHold:
							os << "TakenOffHold";
							break;
						case Trigger::TriggerEvent::LeftMessage:
							os << "LeftMessage";
							break;
						default:
							break;
						}
						return os;
					}

				};
				class DLL_EXPORTS MachineState {
					using TransactionTable = std::map < PhoneState::State, std::vector<std::pair<Trigger::TriggerEvent, PhoneState::State>>>;
				public:
					
					MachineState();					
					const TransactionTable & getTransactionTable() const;
					const PhoneState::State& getCurrentState() const;
					bool transistState(int input) ;
				private:
					TransactionTable m_rules;
					PhoneState::State m_currentState;
				};


				
			}
		}
	}
}

