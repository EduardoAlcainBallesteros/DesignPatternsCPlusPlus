#pragma once
#include <iostream>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/AbstractFactory/HotDrinkFactory.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				class DLL_EXPORTS TeaDrinkFactory : public HotDrinkFactory  {
				public:
					std::unique_ptr<HotDrink> make() const override;
					TeaDrinkFactory();
				};
			}
		}
	}
}

