#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Adapter {
	
				class DLL_EXPORTS INetworkLogger {
				public:
					virtual bool sendLog(const char* message, size_t length) =0;
				
					//virtual void lastMessageSent() = 0;
					virtual ~INetworkLogger() {}
				};

				// Builder Composite for person
				class DLL_EXPORTS NetworkLogger :public INetworkLogger {
				private:
					bool m_lastMessageSent;
				public:
					bool sendLog(const char* message, size_t length) override;
					
					//void lastMessageSent() override;
					virtual ~NetworkLogger();
				};
			}
		}
	}
}

