#include "StructuralPatterns/Decorator/Decorator.hpp"
#include <iostream>
#include <format>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Decorator {
				
				template class ColourCircle2<Circle>;
				//template class ColourCircle2<Rectangle>;
				Circle::Circle()
				{
					
				}
				
				Circle::Circle(const float x, const float y, const float radius) : m_x{x}, m_y{ y }, m_radius{ radius }
				{
				}

				std::string Circle::str()
				{
					return std::format("Circle with radius {}", m_radius);
				}

				float Circle::getRadius()
				{
					return 0.0f;
				}
				void Circle::setRadius(float radius)
				{
					m_radius = radius;
				}

				ColourCircle::ColourCircle(Shape& shape, const std::string& colour) : m_shape{ shape }, m_colour { colour }
				{
					
				}

				std::string ColourCircle::str()
				{
					
					return std::format("{} and colour {}", m_shape.str(), m_colour);
				}
				
				Rectangle::Rectangle(const float x, const float y, const float widthX, const float widthY) : m_x{ x }, m_y{ y }, m_widthX{ widthX }, m_widthY{ widthY }
				{
				}

				std::string Rectangle::str()
				{
					return std::format("Rectangle with width {}, {}", m_widthX, m_widthY);
				}
				template<FamilyMember TShape>
				template<typename ...Args>
				ColourCircle2<TShape>::ColourCircle2(const std::string& colour, Args ...args) : TShape(args...), m_colour{ colour }
				{
				}
			
				template<FamilyMember TShape>
				std::string ColourCircle2<TShape>::str()
				{
					return std::format("{} and colour {}", TShape::str(), m_colour);
				}
					
				
			}
		}
	}
}





