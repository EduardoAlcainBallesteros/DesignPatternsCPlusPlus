#include "CreationalPatterns/Builder/Person.hpp"
#include "CreationalPatterns/Builder/PersonBuilder.hpp"
#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				Person::Person() : m_annualIncome{ 0 } {

				}
				Person::Person(Person&& other)
				: m_streetAddress{ move(other.m_streetAddress) },
					m_postCode{ move(other.m_postCode) },
					m_city{ move(other.m_city) },
					m_companyName{ move(other.m_companyName) },
					m_position{ move(other.m_position) },
					m_annualIncome{ other.m_annualIncome }
				{
				}

				Person& Person::operator=(Person&& other)
				{
					if (this == &other)
						return *this;
					m_streetAddress = move(other.m_streetAddress);
					m_postCode = move(other.m_postCode);
					m_city = move(other.m_city);
					m_companyName = move(other.m_companyName);
					m_position = move(other.m_position);
					m_annualIncome = other.m_annualIncome;
					return *this;
				}
				
				PersonBuilder Person::create() {
					return PersonBuilder{};
				}



				std::string Person::getStreetAddress() {
					return m_streetAddress;
				}
				std::string Person::getPostCode() {
					return m_postCode;
				}
				std::string Person::getCity() {
					return m_city;
				}
				std::string Person::getCompanyName() {
					return m_companyName;
				}
				std::string Person::getPosition() {
					return m_position;
				}

				int Person::getAnualIncome() {
					return m_annualIncome;
				}
			}
		}
	}
}
