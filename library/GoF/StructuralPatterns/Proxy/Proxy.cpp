#include "StructuralPatterns/Proxy/Proxy.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Proxy {
				Bitmap::Bitmap(std::string name) : m_name{name}
				{
					std::cout << "Loading image " << m_name<< std::endl;
				}
				void Bitmap::draw() 
				{

					std::cout << "drawing..." << std::endl;
				}

				LazyBitmap::LazyBitmap(std::string name) : m_bitmap{ nullptr }, m_name { name }
				{
					std::cout << "LazyBitmap image " << m_name << std::endl;
				}
				LazyBitmap::~LazyBitmap()
				{
					if (!m_bitmap) {
						delete m_bitmap;
					}
				}
				void LazyBitmap::draw()
				{
					if (!m_bitmap) {
						m_bitmap = new Bitmap{ m_name };
					}
					m_bitmap->draw();
				}
			}
		}
	}
}


