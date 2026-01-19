#pragma once
#include <iostream>
#include <memory>

#include "IDesignPatternsLibrayDll.hpp"
#include "StructuralPatterns/Adapter/ILogger.hpp"
#include "StructuralPatterns/Adapter/NetworkLogger.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Adapter {
				

				// Builder Composite for person
				class DLL_EXPORTS NetworkLoggerAdapter  : public ILogger{
				private:
					std::shared_ptr<INetworkLogger> m_networkLogger;

				public:
					NetworkLoggerAdapter(std::shared_ptr<INetworkLogger> networkLogger);
					// we can use the override keyword to indicate that a virtual function is intended 
					// to override a virtual function in a base class.  This helps catch errors at compile-time
					// if the override is incorrect.
					bool log(const std::string& message) override;
					virtual ~NetworkLoggerAdapter();
				};
			}
		}
	}
}

