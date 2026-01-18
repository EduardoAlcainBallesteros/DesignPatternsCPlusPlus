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
				class DLL_EXPORTS Tea : public HotDrink {
				private:
					std::string m_teaStatus;
				public:
					virtual void prepare(int volume) override;
					virtual std::string serve() override;
					Tea();
				
				};
			}
		}
	}
}

