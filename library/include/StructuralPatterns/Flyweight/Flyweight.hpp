#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <boost/bimap.hpp>
#include <boost/flyweight.hpp>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Flyweight {
				
				typedef uint32_t key;
                class DLL_EXPORTS User {
		
                public: 
					User(std::string  firstName, std::string lastName);
					const std::string& getFirstName() const;
					const std::string& getLastName() const ;
					friend std::ostream& operator<<(std::ostream& os, const User& user) {
						os << "FirstName:" << user.getFirstName() << " [" << user.firstName << "] " << "LastName:" << user.getLastName() << " [" << user.lastName << "]";
						return os;
					}
				protected:
					static boost::bimap<key, std::string> names;
					static int seed;
					static key add(const std::string& std);
					key firstName;
					key lastName;

                };

				class DLL_EXPORTS UserBoost {
				private:

					boost::flyweight < std::string> m_firstName, m_lastName;
				public:
					UserBoost(std::string  firstName, std::string lastName);
					const std::string& getFirstName() const;
					const std::string& getLastName() const;
					friend std::ostream& operator<<(std::ostream& os, const UserBoost& user) {
						os << "FirstName:" << user.getFirstName()  << "LastName:" << user.getLastName() ;
						return os;
					}
				

				};

				

				

			}
		}
	}
}

