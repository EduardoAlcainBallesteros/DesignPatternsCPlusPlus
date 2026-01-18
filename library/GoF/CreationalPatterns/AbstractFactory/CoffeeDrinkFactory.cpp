#include "CreationalPatterns/AbstractFactory/CoffeeDrinkFactory.hpp"
#include "CreationalPatterns/AbstractFactory/Coffee.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				std::unique_ptr<HotDrink> CoffeeDrinkFactory::make() const
				{
					return std::make_unique<Coffee>();
				}
				CoffeeDrinkFactory::CoffeeDrinkFactory() {

				}
			}
		}
	}
}