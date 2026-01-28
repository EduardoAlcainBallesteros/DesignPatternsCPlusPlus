#include "BehaviourPatterns/Observer/Observer.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Observer {
				
				ObservablePerson::ObservablePerson(std::string name, int age): m_name {name} , m_age{age}
				{
				}
				void ObservablePerson::setAge(int newAge)  {
					if (newAge != m_age) {
						auto oldCanVoteFlag = canVote();
						m_age = newAge;
						auto newCanVoteFlag = canVote();
						// The order is important because boost::any m_lastUpdated;
						// we should set a map with each property update
						if (oldCanVoteFlag != newCanVoteFlag) {
							notify("CanVote", boost::any{ newCanVoteFlag });
						}
						notify("Age", boost::any{ m_age });
					}
					
				}
				const bool ObservablePerson::canVote() const {
					return m_age >= CAN_VOTE_LIMIT;
				}
				const std::string& ObservablePerson::getName() const {
					return m_name;
				}

				void ObservablePerson::notify(const std::string & propertyName, boost::any  propertyValue) {
					for (auto& elem : m_listeners) {
						elem->PersonChanged(*this, propertyName, propertyValue);
					}
				}
				void ObservablePerson::subscribe(PersonListener* pl)
				{
					m_listeners.push_back(pl);
				}
				ConsoleListener::ConsoleListener() {

				}

				void ConsoleListener::PersonChanged(ObservablePerson& person, const std::string& propertyName, const boost::any newValue)
				{

					std::cout << "Person " << person.getName() << " updated by ";
					if (propertyName == "Age") {
						std::cout << any_cast<int>(newValue) ;
					}
					else if (propertyName == "CanVote") {
						std::cout << any_cast<bool>(newValue);
					}
					std::cout << " property name" << propertyName << std::endl;
					m_lastUpdated = newValue;
				}
				boost::any ConsoleListener::getLastUpdated() {
					return m_lastUpdated;
				}
				
			}
		}
	}
}


