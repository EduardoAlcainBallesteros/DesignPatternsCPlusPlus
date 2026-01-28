#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
// https://www.boost.org/doc/libs/latest/doc/html/any.html
#include <boost/any.hpp>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Observer {
				constexpr int CAN_VOTE_LIMIT = 16;
				class ObservablePerson;
				class DLL_EXPORTS PersonListener {
				public:
					virtual ~PersonListener() =default;
					virtual void PersonChanged(ObservablePerson& person, const std::string& propertyName, const boost::any newValue) = 0;
					virtual boost::any getLastUpdated() =0;
				};

				class DLL_EXPORTS ConsoleListener : public PersonListener {
				private:
					boost::any m_lastUpdated;
				public:	
					ConsoleListener();
					virtual void PersonChanged(ObservablePerson& person, const std::string& propertyName, const boost::any newValue) override;
					virtual boost::any getLastUpdated() override;
				};
				class DLL_EXPORTS ObservablePerson {
				private:
					std::string m_name;
					int m_age;
					std::vector<PersonListener* > m_listeners;
				public:
					ObservablePerson(std::string m_name, int age);
					virtual void setAge(int newAge) ;
					virtual const bool canVote() const;
					virtual const std::string & getName() const;
					virtual void subscribe(PersonListener* pl);
					void notify(const std::string& propertyName, boost::any propertyValue);
					friend std::ostream& operator<<(std::ostream& os, const ObservablePerson& user) {
						os << "FirstName:" << user.m_name << " [" << user.m_age << "]";
						return os;
					}
				


				};
				
				
			}
		}
	}
}

