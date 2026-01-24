// MinMax.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <random>
#include <functional>


#include "StructuralPatterns/Composite/CompositeSpecification.hpp"

using Product = DesignPatterns::GoF::StructuralPatterns::Composite::Product;
using ColorSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::ColorSpecification;
using SizeSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::SizeSpecification;

using ProductFilter = DesignPatterns::GoF::StructuralPatterns::Composite::ProductFilter;
using IProductSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::ISpecification<Product>;
using AndSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::AndSpecification<Product>;

using Color = DesignPatterns::GoF::StructuralPatterns::Composite::Color;
using SizeProduct = DesignPatterns::GoF::StructuralPatterns::Composite::Size;

using ProductFilterFunction = DesignPatterns::GoF::StructuralPatterns::Composite::ProductFilterFunction;


void testProductSpecificationFilter() {
	Product apple{ "Apple",Color::Green,SizeProduct::Small };
	Product tree{ "Tree",Color::Blue,SizeProduct::Small };
	Product house{ "House",Color::Green,SizeProduct::Large };
	Product tomato{ "Tomato",Color::Green,SizeProduct::Small };
	std::vector<Product*> all{ &apple,&tree,&house ,&tomato };

	ProductFilter pf;
	AndSpecification andSpecification(std::make_shared<ColorSpecification>(Color::Green),
		std::make_shared<SizeSpecification>(SizeProduct::Small));

	std::vector<Product*> filtered = pf.filterOptimized(all, andSpecification);
	std::cout << "byColourAndSize Spec" << std::endl;

	for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}

	ProductFilterFunction pff;
	auto byName = pff.filterByMemberType("Tomato", &Product::name, all);

	std::cout << "ByName" << std::endl;
	for (auto& item : byName) {
		std::cout << *item << std::endl;
	}

	auto byColour = pff.filterByMemberType(Color::Green, &Product::color, all);
	std::cout << "ByColour" << std::endl;

	for (auto& item : byColour) {
		std::cout << *item << std::endl;
	}

	auto byColourAndSize = pff.filterAndByMemberType(Color::Green, SizeProduct::Small, &Product::color, &Product::size, all);
	std::cout << "byColourAndSize" << std::endl;

	for (auto& item : byColourAndSize) {
		std::cout << *item << std::endl;
	}
}


int main()
{
	testProductSpecificationFilter();
	return EXIT_SUCCESS;
}
