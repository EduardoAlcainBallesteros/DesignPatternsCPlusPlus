#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "Database.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Singleton {
				class DLL_EXPORTS ConfigurableRecordFinder {
				public:
					explicit ConfigurableRecordFinder(Database& db_) : db{ db_ } {

					}

					int total_population(std::vector<std::string> names) {
						int result = 0;
						for (auto& name : names) {
							result += db.get_population(name);
						}
						return result;
					}
					// Ampersand because we cannot instatiate abstract class
					Database& db;
				};
			}
		}
	}
}