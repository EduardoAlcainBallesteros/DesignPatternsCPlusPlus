#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Memento/Memento.hpp"


using BankAccount = DesignPatterns::GoF::BehaviourPatterns::Memento::BankAccount;
using Memento = DesignPatterns::GoF::BehaviourPatterns::Memento::Memento;
using BankAccountUndo = DesignPatterns::GoF::BehaviourPatterns::Memento::BankAccountUndo;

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

TEST(Memento, BankAccountUndoTest) {
	BankAccountUndo bankAccount{ "Eduardo", 100 };

	auto m1 = bankAccount.deposit(50); // 150
	auto m2 = bankAccount.deposit(100); // 250
	EXPECT_EQ(bankAccount.getBalance(), 250);
	bankAccount.undo();
	
	EXPECT_EQ(bankAccount.getBalance(), 150);
	bankAccount.undo();
	
	EXPECT_EQ(bankAccount.getBalance(), 100);
	bankAccount.redo();
	EXPECT_EQ(bankAccount.getBalance(), 150);
	


}

