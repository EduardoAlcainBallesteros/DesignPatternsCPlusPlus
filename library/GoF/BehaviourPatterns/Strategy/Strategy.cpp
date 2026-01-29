#include "BehaviourPatterns/Strategy/Strategy.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Strategy {
				void TextProcessor::appendList(const std::vector<std::string> items)
				{
					m_strategies[m_currentFormat]->start(m_ss);
					for (const auto& item : items) {
						m_strategies[m_currentFormat]->addListItem(m_ss, item);
					}
					m_strategies[m_currentFormat]->end(m_ss);
				}
				void TextProcessor::clear() {
					// Ser empty
					m_ss.str("");
					// set the pointer to zero
					m_ss.clear();
				}
				std::string TextProcessor::str() const {
					return m_ss.str();
				}
				void TextProcessor::setOutputFormat(Outputformat format)
				{
					switch (format)
					{
					case Outputformat::Markdown:
						if (m_strategies.find(Outputformat::Markdown) == std::end(m_strategies)) {
							m_strategies[Outputformat::Markdown] = std::make_unique<MarkdownListStrategy>();
						}
						m_currentFormat = Outputformat::Markdown;
						break;
					case Outputformat::Html:
						if (m_strategies.find(Outputformat::Html) == std::end(m_strategies)) {
							m_strategies[Outputformat::Html] = std::make_unique<HtmlListStrategy>();
						}
						m_currentFormat = Outputformat::Html;
						break;
					
					}
				}
				MarkdownListStrategy::~MarkdownListStrategy()
				{
				}
				void MarkdownListStrategy::start(std::stringstream& ss)
				{
				}
				void MarkdownListStrategy::end(std::stringstream& ss)
				{
				}
				void MarkdownListStrategy::addListItem(std::stringstream& ss, const std::string& str)
				{
					ss << " * " << str << std::endl;
				}


				HtmlListStrategy::~HtmlListStrategy()
				{
				}
				void HtmlListStrategy::start(std::stringstream& ss)
				{
					ss << "<ul>" << std::endl;
				}
				void HtmlListStrategy::end(std::stringstream& ss)
				{
					ss << "</ul>" << std::endl;
				}
				void HtmlListStrategy::addListItem(std::stringstream& ss, const std::string& str)
				{
					ss << "<li>" << str << "</li>" << std::endl;
				}
			}
		}
	}
}


