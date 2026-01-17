#pragma once
#include <iostream>
#include "IDesignPatternsLibrayDll.hpp"


namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace FactoryMethod {
				class DLL_EXPORTS Point  {
				private:
					float m_x;
					float m_y;

					Point(float x, float y);


				public:
					static Point NewCartesianPoint(const float x, float y);
					static Point NewPolarPoint(const float x, float y);

					float getX() const;
					void setX(float value);

					float getY() const;
					void setY(float value);
					//__declspec(property(get=getX, put=setX)) float x;

					friend class PointFactory;
				};
			}
		}
	}
}

