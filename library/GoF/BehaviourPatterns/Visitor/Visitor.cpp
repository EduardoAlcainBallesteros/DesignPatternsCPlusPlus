#include "BehaviourPatterns/Visitor/Visitor.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Visitor {
				

		
				ListItem::~ListItem()
				{
				}

				ListItem::ListItem(const std::string& str) : TextElement(str)
				{
				}

				Paragraph::~Paragraph()
				{
				}

				Paragraph::Paragraph(const std::string& str) : TextElement(str)
				{
				}
				
				TextElement::~TextElement()
				{
				}

				TextElement::TextElement(const std::string& str): Element(), m_text{str}
				{
				}
				
			


				HtmlVisitor::~HtmlVisitor() {

				}
				void HtmlVisitor::visit(const Paragraph& p) {
				}
				void HtmlVisitor::visit(const ListItem& list) {
				}
				void HtmlVisitor::visit(const TextElement& text) {
				}
				std::string HtmlVisitor::str(const Paragraph& p) {
					return "";
				}

			}
		}
	}
}


