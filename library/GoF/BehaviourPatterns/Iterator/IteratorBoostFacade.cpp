#include "BehaviourPatterns/Iterator/IteratorBoostFacade.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Iterator {
				
			
		
				NodeList::NodeList(const std::string& value) : m_value{value}, m_next{ nullptr }
				{
				}

				NodeList::NodeList(const std::string& value, NodeList* const parent) : m_value{ value }, m_next{nullptr}
				{
					parent->m_next = this;
				}

				

			}
		}
	}
}


