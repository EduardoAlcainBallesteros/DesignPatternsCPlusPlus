#include "CreationalPatterns/Prototype/Address.hpp"
#include <filesystem>

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Prototype {

				Address::Address(const std::string& street, const std::string& city, const int suite) : street{ street },
					city{ city },
					suite{ suite }
				{ }

				std::string Address::getStreetAddress() {
					return street;
				}
				std::string Address::getCity() {
					return city;
				}
				int Address::getSuite() {
					return suite;
				}

				void Address::setSuite(int newSuite) {
					suite= newSuite;
				}
			}
		}
	}
}

