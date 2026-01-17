#include "CreationalPatterns/Builder/PersonBuilder.hpp"
#include "CreationalPatterns/Builder/PersonAddressBuilder.hpp"
#include "CreationalPatterns/Builder/PersonJobBuilder.hpp"

#include <iostream>

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {

			

			

				PersonAddressBuilder PersonBuilderBase::lives() const {
					return PersonAddressBuilder{ m_person };
				}
				
				PersonJobBuilder PersonBuilderBase::works() const {
					return PersonJobBuilder{ m_person };
				}
			}
		}
	}
}
