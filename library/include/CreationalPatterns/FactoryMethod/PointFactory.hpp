#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/FactoryMethod/Point.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace FactoryMethod {
				class DLL_EXPORTS PointFactory {
				


				public:
					static Point NewCartesianPoint(const float x, float y);
					static Point NewPolarPoint(const float x, float y);
				};
			}
		}
	}
}

