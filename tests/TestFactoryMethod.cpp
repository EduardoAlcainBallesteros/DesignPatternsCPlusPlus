#include "gtest/gtest.h"
#include <memory>
#include <numbers>
#include "CreationalPatterns/FactoryMethod/Point.hpp"
#include "CreationalPatterns/FactoryMethod/PointFactory.hpp"
using Point = DesignPatterns::GoF::CreationalPatterns::FactoryMethod::Point;
using PointFactory = DesignPatterns::GoF::CreationalPatterns::FactoryMethod::PointFactory;
// https://github.com/boost-ext/di
#include "di.hpp"


TEST(FactoryMethod, NewCartesianPointFactoryMethod) {
	Point cartesianPoint = Point::NewCartesianPoint(2, 3);

	EXPECT_FLOAT_EQ(2, cartesianPoint.getX());
	EXPECT_FLOAT_EQ(3, cartesianPoint.getY());
}

TEST(FactoryMethod, NewCartesianPointPointFactory) {
	PointFactory pf;
	Point cartesianPoint = pf.NewCartesianPoint(2, 3);

	EXPECT_FLOAT_EQ(2, cartesianPoint.getX());
	EXPECT_FLOAT_EQ(3, cartesianPoint.getY());
}

TEST(FactoryMethod, NewPolarPointFactoryMethod) {
	Point cartesianPoint = Point::NewPolarPoint(2, std::numbers::pi_v<float>/4.0f);
	float expected = 1.41421353816986f;
	EXPECT_FLOAT_EQ(expected, cartesianPoint.getX()) << "The result in x: " << cartesianPoint.getX() << " expected:" << expected;
	EXPECT_FLOAT_EQ(expected, cartesianPoint.getY()) << "The result in y: " << cartesianPoint.getY() << " expected:" << expected;
}

TEST(FactoryMethod, NewPolarPointPointFactory) {
	PointFactory pf;
	Point cartesianPoint = pf.NewPolarPoint(2, std::numbers::pi_v<float> / 4.0f);
	float expected = 1.41421353816986f;
	EXPECT_FLOAT_EQ(expected, cartesianPoint.getX()) << "The result in x: "<< cartesianPoint.getX() << " expected:" << expected;
	EXPECT_FLOAT_EQ(expected, cartesianPoint.getY()) << "The result in y: " << cartesianPoint.getY() << " expected:" << expected;
}

