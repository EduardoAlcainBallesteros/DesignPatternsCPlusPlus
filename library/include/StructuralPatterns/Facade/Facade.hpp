#pragma once
#include <iostream>
#include <memory>
#include <string>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Facade {
				
			
                class DLL_EXPORTS GeneriController {
                public: 
                    virtual bool Init() =0;
                    // More..
                    //virtual bool On() =0;
                    //virtual bool Off();
                };

                // Complex subsystem classes
                class DLL_EXPORTS XYAxisController : public GeneriController {
                public:
                    XYAxisController();
                    void moveXY(int x, int y);

                    // Inherited via GeneriController
                    virtual bool Init() override;
                };

                class DLL_EXPORTS ZAxisController : public GeneriController {
                public:
                    ZAxisController();
                    void moveZ(int z);

                    // Inherited via GeneriController
                    bool Init() override;
                };

                class DLL_EXPORTS TiltController : public GeneriController {
                public:
                    TiltController();
                    void tilt(int angle);

                    // Inherited via GeneriController
                    bool Init() override;
                };

                class DLL_EXPORTS RotationController : public GeneriController {
                public:
                    RotationController();
                    void rotate(int angle);

                    // Inherited via GeneriController
                    bool Init() override;
                };

                // Facade class
                class DLL_EXPORTS DeviceController  {
                private:
                    std::unique_ptr<XYAxisController> m_xyController;
                    std::unique_ptr<ZAxisController> m_zController;
                    std::unique_ptr<TiltController> m_tiltController;
                    std::unique_ptr<RotationController> m_rotationController;

                public:
                    DeviceController(std::unique_ptr<XYAxisController> xyController,
                        std::unique_ptr<ZAxisController> zController,
                        std::unique_ptr<TiltController> tiltController,
                        std::unique_ptr<RotationController> rotationController);
                    void moveXY(int x, int y);

                    void moveZ(int z);

                    void tilt(int angle);

                    void rotate(int angle);

                    // Simplified method to move all axes to a specific position
                    void moveTo(int x, int y, int z, int tiltAngle, int rotationAngle);

                    bool initController();
                };

				

				

			}
		}
	}
}

