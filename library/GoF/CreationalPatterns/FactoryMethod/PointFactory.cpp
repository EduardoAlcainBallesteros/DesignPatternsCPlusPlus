#include "CreationalPatterns/FactoryMethod/PointFactory.hpp"

#include <filesystem>
// https://stackoverflow.com/questions/16049306/error-lnk2001-unresolved-external-symbol-private-static-class
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace FactoryMethod {
				Point PointFactory::NewCartesianPoint(const float x, float y) {
					return Point{ x,y };
				}
				// use always std::cos ...etc for math functions cmath
				// see C++ Weekly - Ep 480 - cmath vs math.h vs abs vs std::abs, fight! 
				// https://youtu.be/0kciYs-sK6M?si=R_xqAhUli0nuTHYe
				Point PointFactory::NewPolarPoint(const float r, float theta) {
					return Point{ r * std::cosf(theta), r * std::sinf(theta) };
				}

				}
			}
		}
	}

