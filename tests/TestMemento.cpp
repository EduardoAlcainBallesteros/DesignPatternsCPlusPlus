#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Memento/Memento.hpp"


using BankAccount = DesignPatterns::GoF::BehaviourPatterns::Memento::BankAccount;
using Memento = DesignPatterns::GoF::BehaviourPatterns::Memento::Memento;

TEST(Memento, SimpleBankAccountTest) {
	BankAccount bankAccount{ "Eduardo", 10000 };

	auto m1 =bankAccount.deposit(1000); // 11000
	EXPECT_EQ(bankAccount.getBalance(), 11000);
	auto m2 = bankAccount.deposit(500); // 11500

	EXPECT_EQ(bankAccount.getBalance(), 11500);
	

	
}
TEST(Memento, SimpleBankAccountRecoverTest) {
	BankAccount bankAccount{ "Eduardo", 10000 };

	auto m1 = bankAccount.deposit(1000); // 11000
	EXPECT_EQ(bankAccount.getBalance(), 11000);
	auto m2 = bankAccount.deposit(500); // 11500

	EXPECT_EQ(bankAccount.getBalance(), 11500);
	bankAccount.restore(m1);
	EXPECT_EQ(bankAccount.getBalance(), 11000);
	bankAccount.restore(m2);
	EXPECT_EQ(bankAccount.getBalance(), 11500);


}

