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
				// forward declaration is a way to tell the compiler that a class (or function, or variable) 
				// will be defined later, but you want to use it before its actual definition.
				class PersonJobBuilder;
				class PersonAddressBuilder;
				// Circular dependencies: When two classes depend on each other, you need to forward declare one of them 
				// to break the circular dependency.
				// Header files : In header files, you often want to declare classes, functions, or variables
				// without defining them.The actual definition will be provided in a corresponding implementation file(e.g., .cpp file).
				// Organizing code : Forward declarations help to organize your code by separating the 
				// declaration of a class from its implementation.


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

					PersonAddressBuilder lives() const;
					PersonJobBuilder works() const;
				};
				
				class DLL_EXPORTS PersonBuilder : public PersonBuilderBase {
				//class DLL_EXPORTS PersonBuilder  {
				
					Person p;
				public:
					PersonBuilder() : PersonBuilderBase{ p }
					{
					}

				
					
					
				};
			}
		}
	}
}

