#include "StructuralPatterns/Bridge/Bridge.hpp"
#include <iostream>
#include <format>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Bridge {
				std::string VectorRender::renderCircle(const float x, const float y, const float radius) {
					return std::format("Drawing a vector circle radius {}", radius);
				}

				std::string RasterRender::renderCircle(const float x, const float y, const float radius) {
					return std::format("Drawing a raster circle radius {}", radius);
				}

				Shape::Shape(std::shared_ptr< Render> render) :
					m_render{ render }
				{
				}

				Circle::Circle(std::shared_ptr< Render> render, const float x, const float y, const float radius) : 
					Shape{render}, 
					m_x{ x },
					m_y{ y },
					m_radius{ radius }

			    {
				}
				std::string Circle::draw() {
					return m_render->renderCircle(m_x, m_y, m_radius);
				}
				void Circle::resize(float factor) {
					m_radius *= factor;
				}

			}
		}
	}
}
