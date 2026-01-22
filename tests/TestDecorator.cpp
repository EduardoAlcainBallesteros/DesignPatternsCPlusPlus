#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Decorator/FuntionalDecorator.hpp"
#include "StructuralPatterns/Decorator/Decorator.hpp"

using Logger = DesignPatterns::GoF::StructuralPatterns::Decorator::Logger;
using Shape = DesignPatterns::GoF::StructuralPatterns::Decorator::Shape;
using Circle = DesignPatterns::GoF::StructuralPatterns::Decorator::Circle;
using Rectangle = DesignPatterns::GoF::StructuralPatterns::Decorator::Rectangle;
using ColourCircle = DesignPatterns::GoF::StructuralPatterns::Decorator::ColourCircle;
using ColourCircle2 = DesignPatterns::GoF::StructuralPatterns::Decorator::ColourCircle2<Circle>;

TEST(Decorator, FunctionalDecorator) {
	
	Logger logger([]() { std::cout << "Hello" << std::endl; }, "Greet");
	logger();
}

//template<typename Func>
//auto makeLoggerTemplateArgument(Func func, const std::string& name) {
//	return DesignPatterns::GoF::StructuralPatterns::Decorator::LoggerTemplateArgument<Func>{func,name};
//}

template <typename Func>
class LoggerTemplateArgument2 {
private:
	//https://en.cppreference.com/w/cpp/utility/functional/function.html
	Func m_func;
	std::string m_name;
public:
	LoggerTemplateArgument2(Func func, std::string name);
	void operator()() const;

};
template <typename Func>
LoggerTemplateArgument2 <Func>::LoggerTemplateArgument2(Func func, std::string name) : m_func{ func }, m_name{ name } {

}
template <typename Func>
void LoggerTemplateArgument2 <Func>::operator()() const {
	std::cout << "Enter the function:" << m_name << std::endl;
	m_func();
	std::cout << "Exit the function:" << m_name << std::endl;
}

template<typename Func>
auto makeLoggerTemplateArgument2(Func func, const std::string& name) {
	return LoggerTemplateArgument2<Func>{func, name};
}


// partial specialization
// This is a good approach, as it allows you to define a generic LoggerTemplateArgumentVariadic class that can be specialized for different function types.
template< typename> class LoggerTemplateArgumentVariadic;
template <typename R, typename...Args>
class LoggerTemplateArgumentVariadic<R(Args...)> {
private:
	//https://en.cppreference.com/w/cpp/utility/functional/function.html
	std::function<R(Args...)> m_func;
	std::string m_name;
public:
	LoggerTemplateArgumentVariadic(const std::function<R(Args...)>&  func, std::string name);
	R operator()(Args...args) ;

};
template<typename R, typename ...Args>
LoggerTemplateArgumentVariadic<R(Args...)>::LoggerTemplateArgumentVariadic(const std::function<R(Args...)>& func, std::string name)
	: m_func{ func }, m_name{ name } 
{
}

//template<typename R, typename ...Args>
//LoggerTemplateArgumentVariadic<R, Args...>::LoggerTemplateArgumentVariadic(std::function<R(Args...)>& func, std::string name)
//	: m_func{func}, m_name{name}
//{
//}

template<typename R, typename ...Args>
R LoggerTemplateArgumentVariadic<R(Args...)>::operator()(Args...args)  {
	std::cout << "Enter the function:" << m_name << std::endl;
	R ret = m_func(args...);
	std::cout << "Exit the function:" << m_name << " " << ret << std::endl;
	return ret;
}



template<typename R, typename...Args>
auto makeLoggerTemplateArgumentVariadic(R (*func)(Args...), const std::string& name) {
	return LoggerTemplateArgumentVariadic<R(Args...)>{std::function<R(Args...)>(func), name};
}
double add(const double a, const double b) {
	std::cout << a << " + " << b << "=" << (a+b) << std::endl;
	return a + b;
}
std::string myFuncReverse(std::string str) {
	std::cout <<"Revere" << str << std::endl;
	std::string rev(str);
	std::reverse(std::begin(str), std::end(str));
	return str;
}

TEST(Decorator, FunctionalDecoratorTemplateArgument) {
	
	 //DesignPatterns::GoF::StructuralPatterns::Decorator::LoggerTemplateArgument logger = makeLoggerTemplateArgument([]() { std::cout << "Hello" << std::endl; }, "Greet");
	 //logger();
	//logger();

	LoggerTemplateArgument2 logger2 = makeLoggerTemplateArgument2([]() { std::cout << "Hello" << std::endl; }, "Greet");
	logger2();
}
TEST(Decorator, FunctionalDecoratorTemplateArgumentVariadicAdd) {

	
	auto logger2 = makeLoggerTemplateArgumentVariadic(add,"Add");
	auto ret= logger2(2, 3);
	EXPECT_DOUBLE_EQ(2 + 3, ret);
}

TEST(Decorator, FunctionalDecoratorTemplateArgumentVariadicString) {

	
	auto logger2 = makeLoggerTemplateArgumentVariadic(myFuncReverse, "reverse");
	auto ret = logger2("Hallo");
	EXPECT_EQ("ollaH", ret);
}
 
TEST(Decorator, SimpleDecorator) {
	float radius = 4.0f;
	Circle circle{ 2.0,3.0,radius };
	std::string ret = circle.str();
	std::string expected = std::format("Circle with radius {}", radius);
	EXPECT_EQ(expected, ret);

	ColourCircle colourCircle{ circle, "red" };
	ret = colourCircle.str();
	expected = std::format("Circle with radius {} and colour red", radius);
	EXPECT_EQ(expected, ret);
}

template <typename T>
concept FamilyMember =
std::is_base_of_v<Shape, T>;
template<FamilyMember TShape>
class DLL_EXPORTS ColourCircle3 : public TShape {
protected:

	std::string m_colour;

public:
	template<typename ...Args>
	ColourCircle3(const std::string& colour, Args...args) : TShape(args...), m_colour{ colour } {

	}
	std::string str() {
		return std::format("{} and colour {}", TShape::str(), m_colour);
	}

};

TEST(Decorator, SimpleDecoratorMixinInheritance) {
	float radius = 4.0f;
	ColourCircle3<Circle> colourCircle{ "red",1.0f,2.0f,radius };
	colourCircle.setRadius(radius);
	std::string ret = colourCircle.str();
	std::string expected = std::format("Circle with radius {} and colour red", radius);
	EXPECT_EQ(expected, ret);
	// This does not work
	/*ColourCircle2 colourCircle2{ "red",1.0f,2.0f,radius };
	colourCircle.setRadius(radius);
	ret = colourCircle.str();
	expected = std::format("Circle with radius {} and colour red", radius);
	EXPECT_EQ(expected, ret);*/
}
