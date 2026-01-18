#pragma once
#include <iostream>

#include <memory>
#include <map>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/AbstractFactory/HotDrinkFactory.hpp"



namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				class DLL_EXPORTS DrinkFactory  {
				private:
					// * pointer because there is problem with DLL_EXPORTS
					// The error message "error C2672: 'std::construct_at': no matching overloaded function found" 
					// typically occurs when the compiler is unable to find a suitable overload of the 
					// std::construct_at function, which is a new function introduced in C++20.
					std::map<std::string, std::unique_ptr<HotDrinkFactory>> *factories;
					//std::map<std::string, HotDrinkFactory*> factories;
				public:
					DrinkFactory();
					~DrinkFactory();


					std::unique_ptr<HotDrink> makeDrink(const std::string& name, const int volume);
				};
			}
		}
	}
}

