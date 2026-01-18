#include "CreationalPatterns/AbstractFactory/DrinkFactory.hpp"
#include "CreationalPatterns/AbstractFactory/CoffeeDrinkFactory.hpp"
#include "CreationalPatterns/AbstractFactory/TeaDrinkFactory.hpp"

#include <format>
// https://stackoverflow.com/questions/16049306/error-lnk2001-unresolved-external-symbol-private-static-class
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {

				DrinkFactory::DrinkFactory() {
					factories = new  std::map<std::string, std::unique_ptr<HotDrinkFactory>>();
					(*factories)["coffee"] = std::make_unique<CoffeeDrinkFactory>();
					(*factories)["tea"] = std::make_unique<TeaDrinkFactory>();
				}
				DrinkFactory::~DrinkFactory() {
					std::cout << "Destructor DrinkFactory " << std::endl;
					if(nullptr != factories)
						delete factories;
				}


				std::unique_ptr<HotDrink> DrinkFactory::makeDrink(const std::string& name, const int volume) {
					
					std::unique_ptr<HotDrink> drink = (*factories)[name]->make();
					// TODO
					drink->prepare(volume);
					return drink;
				}
			}
		}
	}
}

