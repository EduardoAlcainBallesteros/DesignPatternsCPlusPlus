#include "CreationalPatterns/Builder/PersonAddressBuilder.hpp"

#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				PersonAddressBuilder::PersonAddressBuilder(Person& person) : PersonBuilderBase{ person } {

				}

				PersonAddressBuilder::Self& PersonAddressBuilder::at(std::string street_address) {
					m_person.m_streetAddress = street_address;
					return *this;
				}

				PersonAddressBuilder::Self& PersonAddressBuilder::with_postcode(std::string post_code) {
					m_person.m_postCode = post_code;
					return *this;
				}

				PersonAddressBuilder::Self& PersonAddressBuilder::in(std::string city) {
					m_person.m_city = city;
					return *this;
				}
			}
		}
	}
}
