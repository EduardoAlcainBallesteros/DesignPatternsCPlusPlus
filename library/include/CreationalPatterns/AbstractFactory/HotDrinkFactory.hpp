#pragma once
#include <iostream>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/AbstractFactory/HotDrink.hpp"

#include <map>
#include <memory>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				
				class DLL_EXPORTS HotDrinkFactory  {
				public:
					virtual std::unique_ptr<HotDrink> make() const = 0;

					
				};
			}
		}
	}
}

