#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Proxy/Proxy.hpp"


using Bitmap = DesignPatterns::GoF::StructuralPatterns::Proxy::Bitmap;
using LazyBitmap = DesignPatterns::GoF::StructuralPatterns::Proxy::LazyBitmap;


TEST(Proxy, SimpleTest) {
	/*Bitmap bitmap;*/
	LazyBitmap lazyBitmap{ "myImage.png" };

	lazyBitmap.draw();
	lazyBitmap.draw();


}

