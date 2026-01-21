#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Bridge/Bridge.hpp"
using Render = DesignPatterns::GoF::StructuralPatterns::Bridge::Render;
using RasterRender = DesignPatterns::GoF::StructuralPatterns::Bridge::RasterRender;
using VectorRender = DesignPatterns::GoF::StructuralPatterns::Bridge::VectorRender;
using Shape = DesignPatterns::GoF::StructuralPatterns::Bridge::Shape;
using Circle = DesignPatterns::GoF::StructuralPatterns::Bridge::Circle;


TEST(Bridge, Draw) {
	std::shared_ptr<Render>  rr = std::make_shared<RasterRender>();
	float x = 10;
	float y = 10;
	float radius = 5;
	Circle circle(rr, x,y,radius);

	std::string expected = std::format("Drawing a raster circle radius {}", radius);

	std::string ret= circle.draw();

	EXPECT_EQ(ret, expected);
	circle.resize(2);
	expected = std::format("Drawing a raster circle radius {}", radius*2);
	ret =circle.draw();
	EXPECT_EQ(ret, expected);
}
