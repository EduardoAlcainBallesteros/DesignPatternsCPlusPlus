#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				class PersonBuilder;

				// Builder Composite for person
				class DLL_EXPORTS Person {
				private:
					
					Person();

				public:
					std::string street_address, post_code, city;

					// employment
					std::string company_name, position;
					int annual_income = 0;
					static PersonBuilder create();

					

					Person(Person&& other);

					Person& operator=(Person&& other);
				

					friend std::ostream& operator<<(std::ostream& os, const Person& obj)
					{
						return os
							<< "street_address: " << obj.street_address
							<< " post_code: "<< obj.post_code
							<< " city: " << obj.city
							<< " company_name: " << obj.company_name
							<< " position: " << obj.position
							<< " annual_income: " << boost::lexical_cast<std::string>(obj.annual_income);
					}

						
					friend class PersonBuilder;
					friend class PersonAddressBuilder;
					friend class PersonJobBuilder;
				};
			}
		}
	}
}

