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
						/*if (oldCanVoteFlag != newCanVoteFlag) {
							notify("CanVote", boost::any{ newCanVoteFlag });
						}*/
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
					std::lock_guard lock(m_mutex);
					for (auto& elem : m_listeners) {
						elem->PersonChanged(*this, propertyName, propertyValue);
					}
				}
				void ObservablePerson::subscribe(PersonListener* pl)
				{
					std::lock_guard lock(m_mutex);
					m_listeners.insert(pl);
				}
				void ObservablePerson::unsubscribe(PersonListener* pl)
				{
					std::lock_guard lock(m_mutex);
					if (pl) {
						auto it = m_listeners.find(pl);  // std::find(std::begin(m_listeners), std::end(m_listeners), pl);
						m_listeners.erase(it);
						
					}
				}
				ConsoleListener::ConsoleListener(): m_calls { 0 } {

				}
				ConsoleListener::ConsoleListener(const std::string& consoleName) : m_consoleName{ consoleName }, m_calls{0} {

				}

				void ConsoleListener::PersonChanged(ObservablePerson& person, const std::string& propertyName, const boost::any newValue)
				{

					std::cout << m_consoleName<< "## Person " << person.getName() << " updated by ";
					if (propertyName == "Age") {
						std::cout << any_cast<int>(newValue) ;
					}
					else if (propertyName == "CanVote") {
						std::cout << any_cast<bool>(newValue);
					}
					std::cout << " property name" << propertyName << std::endl;
					m_lastUpdated = newValue;
					m_calls++;
				}
				boost::any ConsoleListener::getLastUpdated() {
					return m_lastUpdated;
				}
				const int ConsoleListener::getCalls() const{
					return m_calls;
				}
				
			}
		}
	}
}


