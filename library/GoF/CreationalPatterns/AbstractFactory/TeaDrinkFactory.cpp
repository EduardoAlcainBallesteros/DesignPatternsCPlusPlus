#include "CreationalPatterns/AbstractFactory/TeaDrinkFactory.hpp"
#include "CreationalPatterns/AbstractFactory/HotDrink.hpp"
#include "CreationalPatterns/AbstractFactory/Tea.hpp"


namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				std::unique_ptr<HotDrink> TeaDrinkFactory::make() const {
					return std::make_unique<Tea>();
				}
				TeaDrinkFactory::TeaDrinkFactory() {}
			}
		}
	}
}

