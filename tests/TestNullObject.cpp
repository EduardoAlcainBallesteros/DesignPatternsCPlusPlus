#include "gtest/gtest.h"
#include <memory>
#include <format>
#include "StructuralPatterns/NullObject/NullObject.hpp"



using LoggerBankAccount = DesignPatterns::GoF::StructuralPatterns::NullObject::LoggerBankAccount;
using ConsoleLogger = DesignPatterns::GoF::StructuralPatterns::NullObject::ConsoleLogger;
using NullObjectLogger = DesignPatterns::GoF::StructuralPatterns::NullObject::NullObjectLogger;
using BankAccount = DesignPatterns::GoF::StructuralPatterns::NullObject::BankAccount;




TEST(NullObject, SimpleTest) {
	std::shared_ptr<LoggerBankAccount> logger = std::make_shared<ConsoleLogger>();
	BankAccount bankAccount("Eduardo", 1000, logger);

	bankAccount.deposit(1000);
	bankAccount.deposit(500);
	bankAccount.withdraw(1500);
	bankAccount.withdraw(500);

	EXPECT_EQ(bankAccount.getBalance(), 500);

}

TEST(NullObject, SimpleNullObjectTest) {
	std::shared_ptr<LoggerBankAccount> logger = std::make_shared<NullObjectLogger>();
	BankAccount bankAccount("Eduardo", 1000, logger);

	bankAccount.deposit(1000);
	bankAccount.deposit(500);
	bankAccount.withdraw(1500);
	bankAccount.withdraw(500);

	EXPECT_EQ(bankAccount.getBalance(), 500);

}
