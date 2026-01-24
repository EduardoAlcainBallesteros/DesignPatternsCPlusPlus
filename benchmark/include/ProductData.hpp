#pragma once
#include <iostream>
#include <memory>
#include <string>
#include "StructuralPatterns/Composite/CompositeSpecification.hpp"
#include <vector>
using Product = DesignPatterns::GoF::StructuralPatterns::Composite::Product;
namespace DesignPatterns {
	namespace Benchmark {

		constexpr size_t NUM_ELEMENTS = 2 << 10;
		class ProductData {

		private:
			std::vector<Product*> m_products;
			ProductData();
		public:
			static ProductData& Instance();

			// TO avoid that the compiler generates Copy Constructor
			ProductData(const ProductData& other) = delete;
			// Copy assigment
			void operator=(const ProductData& other) = delete;
			// Move assigment
			ProductData& operator=(ProductData&&) = delete;
			// Move constructor
			ProductData(ProductData&&) = delete;

			std::vector<Product*> GetData() const;
		};



	}
}

