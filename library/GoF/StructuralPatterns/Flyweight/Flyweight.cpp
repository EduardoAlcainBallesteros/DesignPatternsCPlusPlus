#include "StructuralPatterns/Flyweight/Flyweight.hpp"
#include <iostream>
#include <format>

namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Flyweight {
				int User::seed = 0;
				boost::bimap<key, std::string> User::names{};
				User::User(std::string firstName, std::string lastName) : firstName{ add(firstName) }, lastName{ add(lastName) }
				{
				}

				key User::add(const std::string& str) {
					auto it = names.right.find(str);
					if (it == names.right.end()) {
						key id = ++seed;
						names.insert(boost::bimap<key, std::string>::value_type(seed, str));
						return id;
					}
					else {
						return it->second;
					}
				}

				const std::string& User::getFirstName() const {
					return names.left.find(firstName)->second;
				}
				const std::string& User::getLastName() const {
					return names.left.find(lastName)->second;
				}
			

				/*std::ostream& operator<<(std::ostream& os, const User& user)
				{
					os << "FirstName:" << user.getFirstName() << "["<< user.firstName << "]" << "LastName:" << user.getLastName()<<  "[" << user.lastName << "]" << std::endl;
					return os;
				}*/

			}
		}
	}
}


