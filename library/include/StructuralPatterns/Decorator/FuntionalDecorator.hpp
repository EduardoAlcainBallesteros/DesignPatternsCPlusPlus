#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Decorator {
				
				class DLL_EXPORTS Logger {
				private:
					//https://en.cppreference.com/w/cpp/utility/functional/function.html
					std::function<void()> m_func;
					std::string m_name;
				public:
					Logger(std::function<void()> func, std::string name);
					void operator()() const;
				
				};
				// It does not work problem with the operator()
				//template <typename Func>
				//class DLL_EXPORTS LoggerTemplateArgument {
				//private:
				//	//https://en.cppreference.com/w/cpp/utility/functional/function.html
				//	Func m_func;
				//	std::string m_name;
				//public:
				//	template<typename Func>
				//	LoggerTemplateArgument(Func func, std::string name) : m_func{ func }, m_name{ name }
				//	{
				//		std::cout << "Const" << std::endl;
				//	}


				//	template<typename Func>
				//	void operator()() {
				//		std::cout << "Enter the function:" << m_name << std::endl;
				//		m_func();
				//		std::cout << "Exit the function:" << m_name << std::endl;

				//	}

				//};

				
			}
		}
	}
}

