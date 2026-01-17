#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/Builder/Person.hpp"
//#include "CreationalPatterns/Builder/PersonJobBuilder.hpp"
//#include "CreationalPatterns/Builder/PersonAddressBuilder.hpp"
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
			/*	class PersonJobBuilder;
				class PersonAddressBuilder;*/
				
				//class DLL_EXPORTS PersonBuilder : public PersonBuilderBase {
				class DLL_EXPORTS PersonBuilder  {
				
					Person p;
				protected:
					Person& m_person;
					explicit PersonBuilder(Person& person)
						: m_person{ person }
					{
					}
				public:
					PersonBuilder() :
						m_person{ p }
					{

					}

				/*	operator Person()
					{
						return std::move(person);
					}*/
					//PersonBuilder();
					/*PersonAddressBuilder lives();
					PersonJobBuilder works();*/
					//Person operator()();
				};
			}
		}
	}
}

