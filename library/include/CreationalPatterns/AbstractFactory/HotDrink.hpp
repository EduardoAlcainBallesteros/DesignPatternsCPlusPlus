#pragma once
#include <iostream>
#include "IDesignPatternsLibrayDll.hpp"


namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				class DLL_EXPORTS HotDrink  {
				public:
					virtual void prepare(int volume) = 0;
					virtual std::string serve() = 0;

				};
			}
		}
	}
}

