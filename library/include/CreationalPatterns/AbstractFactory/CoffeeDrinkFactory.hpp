#pragma once
#include <iostream>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/AbstractFactory/HotDrinkFactory.hpp"


namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				class DLL_EXPORTS CoffeeDrinkFactory : public HotDrinkFactory {
					// Inherited via HotDrinkFactory
				public:
					std::unique_ptr<HotDrink> make() const override;
					CoffeeDrinkFactory();
				};
			}
		}
	}
}

