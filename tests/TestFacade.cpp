#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/Facade/Facade.hpp"


using DeviceController = DesignPatterns::GoF::StructuralPatterns::Facade::DeviceController;
using XYAxisController = DesignPatterns::GoF::StructuralPatterns::Facade::XYAxisController;
using ZAxisController = DesignPatterns::GoF::StructuralPatterns::Facade::ZAxisController;
using TiltController = DesignPatterns::GoF::StructuralPatterns::Facade::TiltController;
using RotationController = DesignPatterns::GoF::StructuralPatterns::Facade::RotationController;




TEST(Facade, DeviceControllerInit) {
	
	std::unique_ptr<XYAxisController> ptr= std::make_unique<XYAxisController>();
	DeviceController device{ std::make_unique<XYAxisController>(),
		std::make_unique<ZAxisController>(),
		std::make_unique<TiltController>(),
		std::make_unique<RotationController>()
	};

	// Using the facade to control the device
	//device.moveTo(10, 20, 30, 45, 90);

	bool ret = device.initController();

	EXPECT_EQ(ret, true);


}
