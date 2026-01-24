#include "include/ProductData.hpp"
#include <random>
#include <format>
using Color = DesignPatterns::GoF::StructuralPatterns::Composite::Color;
using SizeProduct = DesignPatterns::GoF::StructuralPatterns::Composite::Size;
namespace DesignPatterns {
	namespace Benchmark {

		ProductData::ProductData()
		{
			//m_products.reserve(NUM_ELEMENTS);
			std::string prductName = "Product";
			// Create a random number engine with a seed
			std::mt19937 engine(42); // or any other integer value you want to use as the seed

			// Create a distribution for the random numbers
			std::uniform_int_distribution<int> distribution(0, 2);
			for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
				
				Product *p = new Product();
				p->name = std::format("{}-{}", prductName, i);
				// Generate a random color
				p->color = static_cast<Color>(distribution(engine) % 3);

				// Generate a random size
				p->size = static_cast<SizeProduct>(distribution(engine) % 3);
			
				m_products.push_back(p);
				//std::cout << *m_products[i] << std::endl;
			}

		}
		ProductData& ProductData::Instance()
		{
			static ProductData productData;
			return productData;
		}
		std::vector<Product*> ProductData::GetData() const
		{
			/*for (auto& item : m_products) {
				std::cout << *item << std::endl;
			}*/
			return m_products;
		}
	}
}
