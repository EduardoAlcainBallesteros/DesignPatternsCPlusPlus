#include "gtest/gtest.h"
#include <memory>
#include "StructuralPatterns/Adapter/ILogger.hpp"
#include "StructuralPatterns/Adapter/NetworkLoggerAdapter.hpp"
#include "StructuralPatterns/Adapter/NetworkLogger.hpp"
#include <gmock/gmock.h>  // Brings in gMock.
// https://github.com/boost-ext/di
#include "di.hpp"
using ILogger = DesignPatterns::GoF::StructuralPatterns::Adapter::ILogger;
using NetworkLoggerAdapter = DesignPatterns::GoF::StructuralPatterns::Adapter::NetworkLoggerAdapter;
using NetworkLogger = DesignPatterns::GoF::StructuralPatterns::Adapter::NetworkLogger;
using INetworkLogger = DesignPatterns::GoF::StructuralPatterns::Adapter::INetworkLogger;
class MockNetworkLogger : public INetworkLogger {
public:
	MOCK_METHOD(bool, sendLog, (const char* message, size_t length), (override));
	
};


TEST(Adapter, MockNetworkLoggerSimple) {

	std::cout << "Test MockNetworkLoggerSimple" << std::endl;
	using namespace boost;
	auto injector = di::make_injector(di::bind<INetworkLogger>.to<MockNetworkLogger>()

	);
	std::shared_ptr<MockNetworkLogger> networkLogger = std::make_shared<MockNetworkLogger >();
	// //std::weak_ptr weakNetworkLogger = networkLogger;
	std::unique_ptr<ILogger> logger = std::make_unique< NetworkLoggerAdapter>(networkLogger);
	std::string strMsg = "My Message";
	EXPECT_CALL(*networkLogger, sendLog(strMsg.c_str(), strMsg.length()))
		.Times(1);
	logger->log(strMsg);
	
}

TEST(Adapter, NetworkLoggerSimple) {
	std::cout << "Test NetworkLoggerSimple" << std::endl;
	using namespace boost;
	auto injector = di::make_injector(di::bind<INetworkLogger>.to<NetworkLogger>()

	);
	std::shared_ptr<INetworkLogger> networkLogger = injector.create<std::shared_ptr<NetworkLogger>>();
	std::unique_ptr<ILogger> logger = std::make_unique< NetworkLoggerAdapter>(networkLogger);
	std::string strMsg = "My Message";
	
	;
	EXPECT_EQ(true, logger->log(strMsg));

}


