#include "CreationalPatterns/Builder/Person.hpp"
#include "CreationalPatterns/Builder/PersonBuilder.hpp"
#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				Person::Person() {

				}
				Person::Person(Person&& other)
				: street_address{ move(other.street_address) },
					post_code{ move(other.post_code) },
					city{ move(other.city) },
					company_name{ move(other.company_name) },
					position{ move(other.position) },
					annual_income{ other.annual_income }
				{
				}

				Person& Person::operator=(Person&& other)
				{
					if (this == &other)
						return *this;
					street_address = move(other.street_address);
					post_code = move(other.post_code);
					city = move(other.city);
					company_name = move(other.company_name);
					position = move(other.position);
					annual_income = other.annual_income;
					return *this;
				}
				
				PersonBuilder Person::create() {
					return PersonBuilder{};
				}
			}
		}
	}
}
