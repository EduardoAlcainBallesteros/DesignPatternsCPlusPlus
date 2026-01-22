#pragma once
#include <iostream>

#include <string>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Decorator {
				
				class DLL_EXPORTS Shape {
				public:
					virtual std::string str() = 0;
				
				};
				
				class DLL_EXPORTS Circle : public Shape {
				protected:
					float m_x;
					float m_y;
					float m_radius;
				public:
					Circle(const float x, const float y,const float radius);
					Circle();
					virtual std::string str() override;

				};

				class DLL_EXPORTS ColourCircle : public Shape {
				protected:
					Shape& m_shape;
					std::string m_colour;
					
				public:
					
					ColourCircle(Shape& shape ,const std::string& colour);
					virtual std::string str() override;

				};

				class DLL_EXPORTS Rectangle : public Shape {
				protected:
					float m_x;
					float m_y;
					float m_widthX;
					float m_widthY;
					
				public:
					Rectangle(const float x, const float y, const float widthX , const float widthY);
					virtual std::string str() override;

				};

				
			}
		}
	}
}

