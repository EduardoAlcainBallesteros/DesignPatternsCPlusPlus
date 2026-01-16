#include "CreationalPatterns/Builder/HtmlElement.hpp"

#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				HtmlElement::HtmlElement() {

				}
				HtmlElement::HtmlElement(const std::string& name, const std::string& text) : m_name{ name }, m_text{ text } {

				}

				std::string HtmlElement::str(int indent) const {
					//std::cout << m_name <<  " Indent=" << indent << std::endl;
					// std::strstream has been deprecated in favor of std::stringstream
					std::stringstream ss;
					std::string indentStr(INDENT_SIZE * (indent), ' ');
					ss << indentStr << "<" << m_name << ">\n";

					if (m_text.length() > 0) {
						//std::cout << "#" << std::string(INDENT_SIZE * (indent + 1),' ') << "#" << std::endl;
						ss << std::string(INDENT_SIZE * (indent + 1), ' ') << m_text << "\n";
					}

					for (const HtmlElement& element : m_elements) {
						ss << element.str(indent + 1);
					}
					ss << indentStr;
					ss << "</" << m_name << ">\n";
					return ss.str();
				}

				void HtmlElement::addChild(HtmlElement& element) {
					m_elements.push_back(element);
				}
			}
		}
	}
}
