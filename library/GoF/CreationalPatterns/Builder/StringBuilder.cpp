#include "CreationalPatterns/Builder/StringBuilder.hpp"

#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				StringBuilder::StringBuilder(): m_capacity{ 50 }, m_count{ 0 } {

				}
				StringBuilder::StringBuilder(size_t capacity) : m_capacity{ capacity }, m_count{0} {

				}
				StringBuilder& StringBuilder::Append(const std::string& str) {
					size_t len = str.length();
					size_t countPlusLen = m_count + len;
					if (countPlusLen > m_capacity) {
						m_ss << str.substr(0,(countPlusLen - m_capacity));
						m_count += countPlusLen - m_capacity;
					}else{
						m_ss << str;
						m_count += len;
					}
					
					return *this;
				}

				std::string StringBuilder::ToString() {
					return m_ss.str();
				}
			}
		}
	}
}
