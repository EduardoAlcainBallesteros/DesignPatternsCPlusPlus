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

				/*class DLL_EXPORTS PersonJobBuilder  : public PersonBuilderBase {
					typedef PersonJobBuilder Self;
				public:
					explicit PersonJobBuilder(Person& person);

					Self& at(std::string company_name);

					Self& as_a(std::string post_code);

					Self& earning(int annual_income);

				};*/
			}
		}
	}
}

