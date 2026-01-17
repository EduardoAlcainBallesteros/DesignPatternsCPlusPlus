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

					std::string m_streetAddress, m_postCode, m_city;

					// employment
					std::string m_companyName, m_position;
					int m_annualIncome;

				public:
					
					static PersonBuilder create();


					std::string getStreetAddress(); 
					std::string getPostCode();
					std::string getCity();
					std::string getCompanyName();
					std::string getPosition();

					int getAnualIncome();
			
				

					Person(Person&& other);

					Person& operator=(Person&& other);
				

					friend std::ostream& operator<<(std::ostream& os, const Person& obj)
					{
						return os
							<< "street_address: " << obj.m_streetAddress
							<< " post_code: "<< obj.m_postCode
							<< " city: " << obj.m_city
							<< " company_name: " << obj.m_companyName
							<< " position: " << obj.m_position
							<< " annual_income: " << boost::lexical_cast<std::string>(obj.m_annualIncome);
					}

						
					friend class PersonBuilder;
					friend class PersonAddressBuilder;
					friend class PersonJobBuilder;
				};
			}
		}
	}
}

