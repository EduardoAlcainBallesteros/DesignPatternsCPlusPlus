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
				class PersonJobBuilder;
				class PersonAddressBuilder;


				class DLL_EXPORTS PersonBuilderBase
				{
				protected:
					Person& m_person;
					explicit PersonBuilderBase(Person& person)
						: m_person{ person }
					{
					}
				public:
					operator Person() const
					{
						return std::move(m_person);
					}

					// builder facets

					//PersonAddressBuilder lives() const;
					//PersonJobBuilder works() const;
				};
				
				class DLL_EXPORTS PersonBuilder : public PersonBuilderBase {
				//class DLL_EXPORTS PersonBuilder  {
				
					Person p;
				public:
					PersonBuilder() : PersonBuilderBase{ p }
					{
					}

				
					
					//PersonAddressBuilder lives();
					/*PersonJobBuilder works();*/
					Person operator()();
				};
			}
		}
	}
}

