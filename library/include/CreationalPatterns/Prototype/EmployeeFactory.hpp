#pragma once
#include <iostream>
#include <string>
#include <memory>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/Prototype/Contact.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Prototype {
				class DLL_EXPORTS EmployeeFactory
				{
				public:
					static Contact main;
					static Contact aux;

					static std::unique_ptr<Contact> NewMainOfficeEmployee(std::string name, int suite);

					static std::unique_ptr<Contact> NewAuxOfficeEmployee(std::string name, int suite);

				private:
					static std::unique_ptr<Contact> NewEmployee(std::string name, int suite, Contact& proto);
					
				};
			}
		}
	}
}
