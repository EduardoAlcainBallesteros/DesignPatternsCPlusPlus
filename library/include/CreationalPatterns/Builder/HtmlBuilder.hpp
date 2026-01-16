#pragma once
#include <iostream>
#include <fstream>

#include "IDesignPatternsLibrayDll.hpp"
#include  "CreationalPatterns/Builder/HtmlElement.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {

				class DLL_EXPORTS HtmlBuilder {
				private:
					HtmlElement m_root;




				public:
					HtmlBuilder(const std::string& rootName);
					void addChild(std::string childName, std::string childText);
					std::string str() const;
				};

			}
		}
	}
}