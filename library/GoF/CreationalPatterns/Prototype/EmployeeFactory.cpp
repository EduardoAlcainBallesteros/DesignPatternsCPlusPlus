#include "CreationalPatterns/Prototype/EmployeeFactory.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Prototype {
				// Static stuff must be here declared
				Contact EmployeeFactory::main{ "", new Address{ "123 East Dr", "London", 0 } };
				Contact EmployeeFactory::aux{ "", new Address{ "123B East Dr", "London", 0 } };

				std::unique_ptr<Contact> EmployeeFactory::NewMainOfficeEmployee(std::string name, int suite)
				{
					//static Contact p{ "", new Address{ "123 East Dr", "London", 0 } };
					return NewEmployee(name, suite, main);
				}

				std::unique_ptr<Contact> EmployeeFactory::NewAuxOfficeEmployee(std::string name, int suite)
				{
					return NewEmployee(name, suite, aux);
				}



				std::unique_ptr<Contact> EmployeeFactory::NewEmployee(std::string name, int suite, Contact& proto)
				{
					auto result = std::make_unique<Contact>(proto);
					result->setName(name);
					Address * addr= result->getAddress();  
					addr->setSuite(suite);
					return result;
				}
			}
		}
	}
}

