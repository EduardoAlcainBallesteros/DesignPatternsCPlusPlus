// Perf.cpp : Performance for the min max algorithm
//
// https://github.com/google/benchmark/blob/main/docs/user_guide.md
// https://github.com/google/benchmark/blob/main/docs/tools.md
// https://ashvardanian.com/posts/google-benchmark/
#include <iostream>
#include <array>
#include <random>
#include <algorithm>
#include "StructuralPatterns/Composite/CompositeSpecification.hpp"
#include "include/ProductData.hpp"
using Product = DesignPatterns::GoF::StructuralPatterns::Composite::Product;
using ColorSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::ColorSpecification;
using SizeSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::SizeSpecification;

using ProductFilter = DesignPatterns::GoF::StructuralPatterns::Composite::ProductFilter;
using IProductSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::ISpecification<Product>;
using AndSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::AndSpecification<Product>;

using ProductFilterFunction = DesignPatterns::GoF::StructuralPatterns::Composite::ProductFilterFunction;

using Color = DesignPatterns::GoF::StructuralPatterns::Composite::Color;
using SizeProduct = DesignPatterns::GoF::StructuralPatterns::Composite::Size;

using ProductData = DesignPatterns::Benchmark::ProductData;


#include <tbb/parallel_reduce.h>
#include <tbb/parallel_for.h>
#include <benchmark/benchmark.h>

#include <opencv2/core/core.hpp>

class ProductDataTest : public benchmark::Fixture {
protected:
	void SetUp(::benchmark::State& state) override {
		m_elements = state.range(0);
		//std::cout << "Setup" << std::endl;
		all =ProductData::Instance().GetData();



	}
	//void TearDown(::benchmark::State& state) {
	//	//std::cout << "TearDown" << std::endl;
	//	pc_data.clear();
	//}

	size_t m_elements;

	std::vector<Product*> all;

};



BENCHMARK_DEFINE_F(ProductDataTest, productFilterSpecificationFunction)(benchmark::State& state) {
	ProductFilterFunction pff;

	std::vector<Product*> filtered;
	for (auto _ : state) {
		filtered = pff.filterAndByMemberType(Color::Green, SizeProduct::Small, &Product::color, &Product::size, all);
	}
	//std::cout << "productFilterSpecificationFunction Found " << filtered.size() <<std::endl;

	/*for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}*/
}


BENCHMARK_DEFINE_F(ProductDataTest, productFilterSpecification)(benchmark::State& state) {
	//std::cout << "Bench" << std::endl;
	ProductFilter pf;
	AndSpecification andSpecification(std::make_shared<ColorSpecification>(Color::Green),
		std::make_shared<SizeSpecification>(SizeProduct::Small));

	std::vector<Product*> filtered;
	for (auto _ : state) {
		filtered = pf.filter(all, andSpecification);
	}
	//std::cout << "productFilterSpecification Found " << filtered.size() << std::endl;

	/*for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}*/
}

BENCHMARK_DEFINE_F(ProductDataTest, productFilterSpecificationOptimized)(benchmark::State& state) {
	//std::cout << "Bench" << std::endl;
	ProductFilter pf;
	AndSpecification andSpecification(std::make_shared<ColorSpecification>(Color::Green),
		std::make_shared<SizeSpecification>(SizeProduct::Small));

	std::vector<Product*> filtered;
	for (auto _ : state) {
		filtered = pf.filterOptimized(all, andSpecification);
	}
	//std::cout << "productFilterSpecification Found " << filtered.size() << std::endl;

	/*for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}*/
}

BENCHMARK_REGISTER_F(ProductDataTest, productFilterSpecificationOptimized)
//->Arg(1 << 10)
//->Arg(2 << 10)
//->Arg(4 << 10)
//->Arg(8 << 10)
//->Arg(16 << 10)
//->Arg(32 << 10)
//->Arg(64 << 10)
//->Arg(128 << 10)
//->Arg(256 << 10)
//->Arg(512 << 10)
//->Arg(1024 << 10)
->Arg(2048 << 10)->Unit(benchmark::kNanosecond);;

BENCHMARK_REGISTER_F(ProductDataTest, productFilterSpecification)
//->Arg(1 << 10)
//->Arg(2 << 10)
//->Arg(4 << 10)
//->Arg(8 << 10)
//->Arg(16 << 10)
//->Arg(32 << 10)
//->Arg(64 << 10)
//->Arg(128 << 10)
//->Arg(256 << 10)
//->Arg(512 << 10)
//->Arg(1024 << 10)
->Arg(2048 << 10)->Unit(benchmark::kNanosecond);;

BENCHMARK_REGISTER_F(ProductDataTest, productFilterSpecificationFunction)
//->Arg(1 << 10)
//->Arg(2 << 10)
//->Arg(4 << 10)
//->Arg(8 << 10)
//->Arg(16 << 10)
//->Arg(32 << 10)
//->Arg(64 << 10)
//->Arg(128 << 10)
//->Arg(256 << 10)
//->Arg(512 << 10)
//->Arg(1024 << 10)
->Arg(2048 << 10)->Unit(benchmark::kNanosecond);;


BENCHMARK_MAIN();



