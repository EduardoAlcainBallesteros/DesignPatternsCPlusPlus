#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Composite/Composite.hpp"
#include "StructuralPatterns/Composite/CompositeSpecification.hpp"
using ExpressionFloat = DesignPatterns::GoF::StructuralPatterns::Composite::Expression<float>;
using LiteralFloat = DesignPatterns::GoF::StructuralPatterns::Composite::Literal<float>;
using AddExpressionFloat = DesignPatterns::GoF::StructuralPatterns::Composite::AddExpression<float>;

using Product = DesignPatterns::GoF::StructuralPatterns::Composite::Product;
using ColorSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::ColorSpecification;
using SizeSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::SizeSpecification;

using ProductFilter = DesignPatterns::GoF::StructuralPatterns::Composite::ProductFilter;
using IProductSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::ISpecification<Product>;
using AndSpecification = DesignPatterns::GoF::StructuralPatterns::Composite::AndSpecification<Product>;

using ProductFilterFunction = DesignPatterns::GoF::StructuralPatterns::Composite::ProductFilterFunction;

using Color = DesignPatterns::GoF::StructuralPatterns::Composite::Color;
using SizeProduct = DesignPatterns::GoF::StructuralPatterns::Composite::Size;


TEST(Composite, AddSimple) {
	
	float op1Value = 2, op2Value = 5, op3Value = 7;
	
	/*td::shared_ptr<LiteralFloat> op1 = std::make_shared<LiteralFloat>(op1Value);
	std::shared_ptr<LiteralFloat> op2 = std::make_shared<LiteralFloat>(op2Value);
	std::shared_ptr<LiteralFloat> op3 = std::make_shared<LiteralFloat>(op3Value);
	std::shared_ptr<AddExpressionFloat> expr1 = std::make_shared<AddExpressionFloat>(op2, op3);
	std::shared_ptr<AddExpressionFloat> expr2 = std::make_shared<AddExpressionFloat>(op1, expr1);*/
	
	AddExpressionFloat expr2(std::make_shared<LiteralFloat>(op1Value),
		std::make_shared<AddExpressionFloat>(std::make_shared<LiteralFloat>(op2Value), std::make_shared<LiteralFloat>(op3Value)));


	EXPECT_FLOAT_EQ(expr2.eval(), (op1Value + (op2Value + op3Value)));

}


TEST(Composite, AddSimplePrintLiterals) {

	float op1Value = 2, op2Value = 5, op3Value = 7;

	

	AddExpressionFloat expr2(std::make_shared<LiteralFloat>(op1Value),
		std::make_shared<AddExpressionFloat>(std::make_shared<LiteralFloat>(op2Value), std::make_shared<LiteralFloat>(op3Value)));


	EXPECT_FLOAT_EQ(expr2.eval(), (op1Value + (op2Value + op3Value)));

	std::vector<float> vec;

	expr2.collect(vec);

	EXPECT_EQ(vec.size(), 3);

	EXPECT_FLOAT_EQ(vec[0], op1Value );
	EXPECT_FLOAT_EQ(vec[1], op2Value );
	EXPECT_FLOAT_EQ(vec[2], op3Value);


}



TEST(Composite, SpecificationSimple) {

	Product apple{ "Apple",Color::Green,SizeProduct::Small };
	Product tree{ "Tree",Color::Blue,SizeProduct::Small };
	Product house{ "House",Color::Green,SizeProduct::Large };
	Product tomato{ "Tomato",Color::Green,SizeProduct::Small};
	std::vector<Product*> all{ &apple,&tree,&house ,&tomato};

	ProductFilter pf;
	AndSpecification andSpecification(std::make_shared<ColorSpecification>(Color::Green),
	std::make_shared<SizeSpecification>(SizeProduct::Small) );
	
	std::vector<Product*> filtered= pf.filter(all, andSpecification);

	EXPECT_EQ(2, filtered.size());

	EXPECT_EQ(all[0]->name, filtered[0]->name);

	EXPECT_EQ(all[3]->name, filtered[1]->name);


	/*for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}*/

}


TEST(Composite, SpecificationCompareWithSpecFunc) {

	Product apple{ "Apple",Color::Green,SizeProduct::Small };
	Product tree{ "Tree",Color::Blue,SizeProduct::Small };
	Product house{ "House",Color::Green,SizeProduct::Large };
	Product tomato{ "Tomato",Color::Green,SizeProduct::Small };
	std::vector<Product*> all{ &apple,&tree,&house ,&tomato };

	ProductFilter pf;
	AndSpecification andSpecification(std::make_shared<ColorSpecification>(Color::Green),
		std::make_shared<SizeSpecification>(SizeProduct::Small));

	std::vector<Product*> filtered = pf.filter(all, andSpecification);
	ProductFilterFunction pff;
	std::vector<Product*> filtered2 = pff.filterAndByMemberType(Color::Green, SizeProduct::Small, &Product::color, &Product::size, all);
	EXPECT_EQ(filtered2.size(), filtered.size());

	EXPECT_EQ(filtered2[0]->name, filtered[0]->name);

	EXPECT_EQ(filtered2[1]->name, filtered[1]->name);


	/*for (auto& item : filtered) {
		std::cout << *item << std::endl;
	}*/

}
