#include "CreationalPatterns/FactoryMethod/Point.hpp"

#include <cmath>
// https://stackoverflow.com/questions/16049306/error-lnk2001-unresolved-external-symbol-private-static-class
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace FactoryMethod {
				Point::Point(float x, float y) :m_x{ x }, m_y{ y } {

				}
				Point Point::NewCartesianPoint(const float x, float y) {
					return Point{ x,y };
				}
				// use always std::cos ...etc for math functions cmath
				// see C++ Weekly - Ep 480 - cmath vs math.h vs abs vs std::abs, fight! 
				// https://youtu.be/0kciYs-sK6M?si=R_xqAhUli0nuTHYe
				Point Point::NewPolarPoint(const float r, float theta) {
					return Point{ r * std::cosf(theta), r * std::sinf(theta) };
				}

				static Point NewCartesianPoint(const float x, float y);
				static Point NewPolarPoint(const float x, float y);

				float Point::getX() const { return m_x; }
				void Point::setX(float value) { m_x = value; }

				float Point::getY() const { return m_y; }
				void Point::setY(float value) { m_y = value; }
			}
		}
	}
}

