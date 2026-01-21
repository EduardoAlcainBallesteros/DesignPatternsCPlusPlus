#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Composite/Composite.hpp"
using ExpressionFloat = DesignPatterns::GoF::StructuralPatterns::Composite::Expression<float>;
using LiteralFloat = DesignPatterns::GoF::StructuralPatterns::Composite::Literal<float>;
using AddExpressionFloat = DesignPatterns::GoF::StructuralPatterns::Composite::AddExpression<float>;


TEST(Composite, AddSimple) {
	
	float op1Value = 2, op2Value = 5, op3Value = 7;
	
	std::shared_ptr<LiteralFloat> op1 = std::make_shared<LiteralFloat>(op1Value);
	std::shared_ptr<LiteralFloat> op2 = std::make_shared<LiteralFloat>(op2Value);
	std::shared_ptr<LiteralFloat> op3 = std::make_shared<LiteralFloat>(op3Value);
	std::shared_ptr<AddExpressionFloat> expr1 = std::make_shared<AddExpressionFloat>(op2, op3);
	std::shared_ptr<AddExpressionFloat> expr2 = std::make_shared<AddExpressionFloat>(op1, expr1);
	



	EXPECT_FLOAT_EQ(expr2->eval(), (op1Value + (op2Value + op3Value)));

}
