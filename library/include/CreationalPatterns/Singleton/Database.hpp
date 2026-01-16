#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Singleton {
				class DLL_EXPORTS  Database {
				public:
					virtual int get_population(const std::string& name) = 0;
				};
			}
		}
	}
}
