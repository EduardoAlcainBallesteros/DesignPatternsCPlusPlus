#include "StructuralPatterns/Facade/Facade.hpp"
#include <iostream>
#include <format>

namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Facade {
				DeviceController::DeviceController(std::unique_ptr<XYAxisController> xyController,
					std::unique_ptr<ZAxisController> zController,
					std::unique_ptr<TiltController> tiltController,
					std::unique_ptr<RotationController> rotationController): m_xyController{ std::move(xyController)},
					m_zController{ std::move(zController) },
					m_tiltController{ std::move(tiltController) },
					m_rotationController{ std::move(rotationController) }

				{
				}
				XYAxisController::XYAxisController()
				{
				}
				void XYAxisController::moveXY(int x, int y)
				{
				}
				bool XYAxisController::Init()
				{
					// Doing some initialization;
					return false;
				}
				
				RotationController::RotationController()
				{
				}

				void RotationController::rotate(int angle)
				{
				}

				void DeviceController::moveTo(int x, int y, int z, int tiltAngle, int rotationAngle)
				{
				}

				bool DeviceController::initController() {
					return false;
				}

				bool RotationController::Init()
				{
					return false;
				}

				TiltController::TiltController()
				{
				}

				void TiltController::tilt(int angle)
				{
				}

				bool TiltController::Init()
				{
					return false;
				}

				ZAxisController::ZAxisController()
				{
				}

				void ZAxisController::moveZ(int z)
				{
				}

				bool ZAxisController::Init()
				{
					return false;
				}

			}
		}
	}
}


