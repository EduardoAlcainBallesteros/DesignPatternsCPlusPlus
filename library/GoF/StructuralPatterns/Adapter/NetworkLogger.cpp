#include "StructuralPatterns/Adapter/NetworkLogger.hpp"
#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Adapter {
				bool NetworkLogger::sendLog(const char* message, size_t length) {
					m_lastMessageSent = true;
					// Simulate sending log over network
					std::cout << "Sending log over network: " << message << std::endl;
					return true;
				}
				
				NetworkLogger::~NetworkLogger() {
					std::cout << "Destructor NetworkLogger"  << std::endl;
				}
				//void  NetworkLogger::lastMessageSent() {
				//	//return m_lastMessageSent;
				//}
			}
		}
	}
}
