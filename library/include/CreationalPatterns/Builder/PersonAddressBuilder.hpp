#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/Builder/PersonBuilder.hpp"
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {

				/*class DLL_EXPORTS PersonAddressBuilder : public PersonBuilder {
					typedef PersonAddressBuilder Self;
				public:
					explicit PersonAddressBuilder(Person& person);

					Self& at(std::string street_address);

					Self& with_postcode(std::string post_code);

					Self& in(std::string city);
				};*/
			}
		}
	}
}

