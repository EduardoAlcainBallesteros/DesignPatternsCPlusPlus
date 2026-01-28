#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>

#include "IDesignPatternsLibrayDll.hpp"
// https://www.boost.org/doc/libs/latest/libs/iterator/doc/index.html
namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Iterator {
				class DLL_EXPORTS NodeList {
				public:
					explicit NodeList(const std::string & value);
					explicit NodeList(const std::string& value, NodeList * const parent);
				//private:
					std::string m_value;
					NodeList * m_next;
					friend std::ostream& operator<<(std::ostream& os, const NodeList& node) {
						os << node.m_value;
						return os;
					}
				};
				
			}
		}
	}
}

