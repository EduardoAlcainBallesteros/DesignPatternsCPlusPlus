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
						m_age = newAge;
						notify("Age");
					}
					
				}
				const std::string& ObservablePerson::getName() const {
					return m_name;
				}

				void ObservablePerson::notify(const std::string & propertyName) {
					for (auto& elem : m_listeners) {
						elem->PersonChanged(*this, propertyName, boost::any{ m_age });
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


