#include "StructuralPatterns/Adapter/NetworkLoggerAdapter.hpp"
#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Adapter {
				NetworkLoggerAdapter::NetworkLoggerAdapter(std::shared_ptr<INetworkLogger> networkLogger)  {
					 m_networkLogger = networkLogger;

				}
				bool NetworkLoggerAdapter::log(const std::string& message) {
				
					return m_networkLogger->sendLog(message.c_str(), message.size());
				}
				NetworkLoggerAdapter::~NetworkLoggerAdapter() {
					std::cout << "Desturctor NetworkLoggerAdapter" << std::endl;
				}
			}
		}
	}
}
