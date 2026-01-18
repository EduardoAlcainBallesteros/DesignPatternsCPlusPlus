#pragma once
#include <iostream>
#include <string>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Prototype {
				class DLL_EXPORTS  Address{
				private:
					std::string street;
					std::string city;
					int suite;
				public:
					Address(const std::string& street, const std::string& city, const int suite);

					friend std::ostream& operator<<(std::ostream& os, const Address& obj)
					{
						return os
							<< "street: " << obj.street
							<< " city: " << obj.city
							<< " suite: " << obj.suite;
					}

					std::string getStreetAddress();
					std::string getCity();
					int getSuite();
					void setSuite(int newSuite);
				
				};
			}
		}
	}
}
