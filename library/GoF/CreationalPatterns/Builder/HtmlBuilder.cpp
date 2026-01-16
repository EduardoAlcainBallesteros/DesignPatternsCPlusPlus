#include "CreationalPatterns/Builder/HtmlBuilder.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				HtmlBuilder::HtmlBuilder(const std::string& rootName) : m_root{ rootName ,"" } {

				}
				void HtmlBuilder::addChild(std::string childName, std::string childText) {
					HtmlElement element{ childName,childText };
					m_root.addChild(element);
				}

				std::string HtmlBuilder::str() const {
					return m_root.str();
					//return "Hello";

				}
			}
		}
	}
}