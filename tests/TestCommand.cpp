#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Command/Command.hpp"


using BankAccount = DesignPatterns::GoF::BehaviourPatterns::Command::BankAccount;
using Command = DesignPatterns::GoF::BehaviourPatterns::Command::Command;


TEST(Command, SimpleBankAccountTest) {
	BankAccount bankAccount{ "Eduardo", 10000 };

	bankAccount.withdraw(1000);

	EXPECT_EQ(bankAccount.getBalance(), 9000);
	
}

TEST(Command, VectorCommands) {
	BankAccount bankAccount{ "Eduardo", 20 };
	std::vector<Command> commands = {
		Command {bankAccount,Command::Action::deposit,100},
		Command {bankAccount,Command::Action::withdraw,50},

	};
	for(auto& command : commands) {
		command.execute();
	}

	EXPECT_EQ(bankAccount.getBalance(),70);

}
