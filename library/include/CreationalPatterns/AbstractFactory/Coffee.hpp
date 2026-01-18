#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/AbstractFactory/HotDrink.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace AbstractFactory {
				class DLL_EXPORTS Coffee : public HotDrink {
				private:
					std::string m_coffeeStatus;
				public:
					virtual void prepare(int volume) override;
					virtual std::string serve() override;
					Coffee();
				};
			}
		}
	}
}

