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
			namespace Builder {

				// Similar functionality as in C#
				// https://github.com/dotnet/runtime/blob/5535e31a712343a63f5d7d796cd874e563e5ac14/src/libraries/System.Private.CoreLib/src/System/Text/StringBuilder.cs
				class DLL_EXPORTS StringBuilder {
				private:
					size_t m_capacity;
					size_t m_count;
					std::stringstream m_ss;


				public:
					StringBuilder();
					StringBuilder(size_t capacity);
					StringBuilder& Append(const std::string& str);
					std::string ToString();

				};
			}
		}
	}
}

