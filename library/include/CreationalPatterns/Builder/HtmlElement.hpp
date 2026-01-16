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

				constexpr int INDENT_SIZE = 2;
				class DLL_EXPORTS HtmlElement {
				private:
					std::string m_name;
					std::string m_text;
					std::vector<HtmlElement> m_elements;


				public:
					HtmlElement();
					HtmlElement(const std::string& name, const std::string& text);
					std::string str(int indent = 0) const;
					void addChild(HtmlElement& element);

				};
			}
		}
	}
}

