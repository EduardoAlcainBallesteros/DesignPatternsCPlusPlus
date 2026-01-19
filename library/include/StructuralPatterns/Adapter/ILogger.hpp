#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns{
			namespace Adapter {
				
				
				class DLL_EXPORTS ILogger {					

				public:
					virtual bool log(const std::string& message) = 0;
					// Needed when using the shared_ptr<ILogger> =std::make_shared<Concrete>()
					// so that the concrete destructor (virtual) can be called 
					virtual ~ILogger() {}
				};
			}
		}
	}
}

