#include "StructuralPatterns/Decorator/FuntionalDecorator.hpp"
#include <iostream>
#include <format>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Decorator {
				
				Logger::Logger(std::function<void()> func, std::string name) : m_func{ func }, m_name{ name } {

				}
				void Logger::operator()() const {
					std::cout << "Enter the function:"<< m_name << std::endl;
					m_func();
					std::cout << "Exit the function:" << m_name << std::endl;

				}

				
			}
		}
	}
}





