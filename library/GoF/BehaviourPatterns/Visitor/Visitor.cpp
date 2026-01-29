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

				void ListItem::accept(Visitor& visitor)
				{
					visitor.visit(*this);
				}

				Paragraph::~Paragraph()
				{
				}

				Paragraph::Paragraph(const std::string& str) : TextElement(str)
				{
				}

				void Paragraph::accept(Visitor& visitor)
				{
					visitor.visit(*this);
				}
				
				TextElement::~TextElement()
				{
				}

				TextElement::TextElement(const std::string& str): Element(), m_text{str}
				{
				}
				
				const std::string TextElement::getText() const {
					return m_text;
				}




				HtmlVisitor::~HtmlVisitor() {

				}
				void HtmlVisitor::visit(const Paragraph& p) {
					m_ss << "<p>" << p.getText() << "</p>" << std::endl;
				}
				void HtmlVisitor::visit(const ListItem& list) {
					m_ss << "<li>" << list.getText() << "</li>" << std::endl;
				}
				
				void HtmlVisitor::visit(const TextElement& text) {
				}
				const std::string HtmlVisitor::str() const{
					return m_ss.str();
				}

			}
		}
	}
}


