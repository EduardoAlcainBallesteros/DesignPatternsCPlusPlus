#pragma once
#include <iostream>
#include <memory>
#include <string>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Bridge {
	
				class DLL_EXPORTS Render {
				public:
					virtual std::string renderCircle(const float x, const float y, const float radius) =0;
				};

				
				class DLL_EXPORTS VectorRender :public Render {
				private:
					bool m_lastMessageSent;
				public:
					virtual std::string renderCircle(const float x, const float y, const float radius) override;
				};

				class DLL_EXPORTS RasterRender :public Render {
				private:
					bool m_lastMessageSent;
				public:
					virtual std::string renderCircle(const float x, const float y, const float radius) override;
				};

				class DLL_EXPORTS Shape {
				protected:
					std::shared_ptr< Render> m_render;

					Shape(std::shared_ptr< Render> render);

					virtual std::string draw()=0;
					virtual void resize(float factor) = 0;
				};

				class DLL_EXPORTS Circle : public Shape {
				private: 
					float m_x;
					float m_y;
					float m_radius;
				public:
					

					Circle(std::shared_ptr< Render> render, const float x, const float y, const float radius);

					virtual std::string draw()override;
					virtual void resize(float factor) override;
				};
			}
		}
	}
}

