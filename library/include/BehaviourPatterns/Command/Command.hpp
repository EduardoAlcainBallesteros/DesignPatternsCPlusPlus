#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Command {
				constexpr int LIMIT = -500;
				class DLL_EXPORTS BankAccount {
				private:
					std::string m_name;
					int m_balance;
					
				public:
					BankAccount(std::string m_name, int balance);
					void deposit(int amount);
					void withdraw(int amount);

					friend std::ostream& operator<<(std::ostream& os, const BankAccount& user) {
						os << "FirstName:" << user.m_name << " [" << user.m_balance << "]";
						return os;
					}
					const int getBalance() const;


				};
				class DLL_EXPORTS ICommand {
				public:
					~ICommand() {};
					virtual void execute()const = 0;
					virtual void undo() const = 0;
				};


				class DLL_EXPORTS Command : public ICommand {
				public:
					enum Action { withdraw, deposit };
					explicit Command(BankAccount& bankAccount, Action action, int amount);
					void execute() const override ;
					void undo() const override;
					
				private:
					BankAccount& m_bankAccount;
					Action m_action;
					int m_amount;
				
				};
				
			}
		}
	}
}

