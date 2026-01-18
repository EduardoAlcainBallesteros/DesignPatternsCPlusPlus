#include "CreationalPatterns/AbstractFactory/Coffee.hpp"

#include <format>
// https://stackoverflow.com/questions/16049306/error-lnk2001-unresolved-external-symbol-private-static-class
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				void Coffee::prepare(int volume)  {
					m_coffeeStatus = std::format("Grind some bean, boild water, pour {} ml", volume);
				}

				std::string Coffee::serve() {
					return m_coffeeStatus;
				}
				Coffee::Coffee() : m_coffeeStatus{ "" } {
				}
			}
		}
	}
}

