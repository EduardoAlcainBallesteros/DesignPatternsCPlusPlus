#include "BehaviourPatterns/Command/Command.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Command {
				BankAccount::BankAccount(std::string name, int balance) : m_name{name}, m_balance{balance}
				{
				}
				void BankAccount::deposit(int amount)
				{
					
					m_balance += amount;
					std::cout << std::format("Desposited {} Balance={}", amount, m_balance)<<std::endl;
				}

				void BankAccount::withdraw(int amount)
				{
					if (m_balance- amount >= LIMIT) {
						
						m_balance -= amount;
						std::cout << std::format("Withdraw {} Balance={}", amount, m_balance) << std::endl;
					}
					else {

						std::cout << std::format("Warning Desposited {} Balance={}", amount, m_balance) << std::endl;
					}
				}

				const int BankAccount::getBalance() const {
					return m_balance;
				}

				Command::Command(BankAccount& bankAccount, Action action, int amount) : m_bankAccount{ bankAccount }, m_action{ action }, m_amount{ amount }
				{
				}
				void Command::execute() const {
					switch (m_action)
					{
					case DesignPatterns::GoF::BehaviourPatterns::Command::Command::withdraw:
						m_bankAccount.withdraw(m_amount);
						break;
					case DesignPatterns::GoF::BehaviourPatterns::Command::Command::deposit:
						m_bankAccount.deposit(m_amount);
						break;
					default:
						break;
					}
				}
				void Command::undo() const {
					switch (m_action)
					{
					case DesignPatterns::GoF::BehaviourPatterns::Command::Command::withdraw:
						m_bankAccount.deposit(m_amount);
						break;
					case DesignPatterns::GoF::BehaviourPatterns::Command::Command::deposit:
						m_bankAccount.withdraw(m_amount);
						
						break;
					default:
						break;
					}
				}

		
			}
		}
	}
}


