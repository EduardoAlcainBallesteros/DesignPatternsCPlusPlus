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



std::vector<Product*> filter(const std::vector<Product*>& products, std::function<bool(Product*)> func)
{
	
	std::vector<Product*> filtered;
	std::copy_if(std::begin(products), std::end(products), std::back_inserter(filtered), func);
	
	return filtered;
}

template <typename T, typename MemberType>
std::vector<Product*> filterByMemberType(T t, MemberType mt, std::vector<Product*> prod)
{
	return filter(prod, [&t, mt](Product* p)
		{
		//	std::cout << "Check " << t << " " << p->*mt << std::endl;
			return p->*mt == t;
		}
	);
}

template <typename T1, typename T2, typename MemberType1 , typename MemberType2>
std::vector<Product*> filterAndByMemberType(T1 t1, T2 t2, MemberType1 mt1, MemberType2 mt2, std::vector<Product*> prod)
{
	return filter(prod, [&t1,&t2, mt1,mt2](Product* p)
		{
			//	std::cout << "Check " << t << " " << p->*mt << std::endl;
			return p->*mt1 == t1 && p->*mt2 == t2;
		}
	);
}

void testProductSpecificationFilter() {
	Product apple{ "Apple",Color::Green,SizeProduct::Small };
	Product tree{ "Tree",Color::Blue,SizeProduct::Small };
	Product house{ "House",Color::Green,SizeProduct::Large };
	Product tomato{ "Tomato",Color::Green,SizeProduct::Small };
	std::vector<Product*> all{ &apple,&tree,&house ,&tomato };

	ProductFilter pf;
	AndSpecification andSpecification(std::make_shared<ColorSpecification>(Color::Green),
		std::make_shared<SizeSpecification>(SizeProduct::Small));

	std::vector<Product*> filtered = pf.filter(all, andSpecification);
	std::cout << "byColourAndSize Spec" << std::endl;

	for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}


	auto byName = filterByMemberType("Tomato", &Product::name, all);

	std::cout << "ByName" << std::endl;
	for (auto& item : byName) {
		std::cout << *item << std::endl;
	}

	auto byColour = filterByMemberType(Color::Green, &Product::color, all);
	std::cout << "ByColour" << std::endl;

	for (auto& item : byColour) {
		std::cout << *item << std::endl;
	}

	auto byColourAndSize = filterAndByMemberType(Color::Green, SizeProduct::Small, &Product::color, &Product::size, all);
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
