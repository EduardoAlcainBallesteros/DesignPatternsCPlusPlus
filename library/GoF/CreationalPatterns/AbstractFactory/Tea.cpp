#include "CreationalPatterns/AbstractFactory/Tea.hpp"
#include <format>
// https://stackoverflow.com/questions/16049306/error-lnk2001-unresolved-external-symbol-private-static-class
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				void Tea::prepare(int volume)  {
					m_teaStatus= std::format("Take tea bag, boil water, pour {} ml, add some lemon", volume);
				}
				Tea::Tea() : m_teaStatus{ "" } {}

				std::string Tea::serve() {
					return m_teaStatus;
				}
			}
		}
	}
}

