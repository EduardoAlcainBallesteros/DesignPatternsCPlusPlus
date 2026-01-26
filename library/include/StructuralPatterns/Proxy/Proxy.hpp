#pragma once
#include <iostream>
#include <string>
#include <memory>

#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Proxy {
				
				class DLL_EXPORTS Image {
				public:
					virtual void draw() =0;
					
				};
				class DLL_EXPORTS Bitmap : public Image {
				private:
					std::string m_name;
				public:
					Bitmap(std::string  name);
					virtual void draw() override;

				};

				class DLL_EXPORTS LazyBitmap : public Image {
				private:
					Bitmap* m_bitmap;
					std::string m_name;
				public:
					LazyBitmap(std::string name);
					~LazyBitmap();
					virtual void draw() override;

				};
				

				

			}
		}
	}
}

