#include "gtest/gtest.h"
#include <vector>
#include <format>
#include "BehaviourPatterns/Command/Command.hpp"


using BankAccount = DesignPatterns::GoF::BehaviourPatterns::Command::BankAccount;
using Command = DesignPatterns::GoF::BehaviourPatterns::Command::Command;
using ICommand = DesignPatterns::GoF::BehaviourPatterns::Command::ICommand;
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

// I  have problem when using DLL_EXPORTS for the class
//When you try to export a class from a DLL that derives from std::vector, you're likely to encounter issues because of the way C++ handles templates and the way DLLs export symbols. Here are some reasons why you might be having problems:
//
//Templates are not exported : Templates, like std::vector, are not exported from a DLL by default.This is because templates are instantiated at compile - time, and the resulting code is not stored in the DLL.When you try to export a class that derives from std::vector, the compiler doesn't know how to export the template instantiation.
//Name mangling : C++ compilers use name mangling to encode the names of functions and classes.When you export a class from a DLL, the name mangling scheme used by the compiler can cause issues.The mangled name of the class may not match the expected name, leading to linker errors or runtime issues.
//Dependency on the C++ runtime : std::vector is part of the C++ Standard Library, which is implemented by the C++ runtime library(e.g., libc++ or libstdc++).When you export a class that derives from std::vector, you're implicitly exporting a dependency on the C++ runtime library. This can cause issues if the DLL and the application using the DLL are built with different C++ runtime libraries or versions.
//Symbol visibility : When you export a class from a DLL, you need to ensure that the symbols(functions, variables, etc.) are visible to the outside world.However, C++ compilers often use visibility attributes to control symbol visibility.If the visibility attributes are not set correctly, the exported symbols may not be visible to the application using the DLL.
class  CommandList : std::vector<Command>, public ICommand {
public:
	//  _EXPORT_STD template <class _Ty, class _Alloc = allocator<_Ty>>
	// class vector { // varying size array of values
	//  using value_type      = _Ty;
	explicit CommandList(const std::initializer_list<value_type>& _Ilist) : std::vector<value_type>(_Ilist) {

	}
	void execute() const override {

		for (auto& command : *this) {
			command.execute();
		}
	}
	void undo() const override {		
		for (auto it = rbegin(); it != rend(); it++) {
			it->undo();
		}
	}



};

TEST(Command, VectorCommandsComposite) {
	BankAccount bankAccount{ "Eduardo", 20 };
	CommandList commands  {
		Command {bankAccount,Command::Action::deposit,100},
		Command {bankAccount,Command::Action::withdraw,50},

	};
	commands.execute();
	commands.undo();

	EXPECT_EQ(bankAccount.getBalance(), 20);

}
