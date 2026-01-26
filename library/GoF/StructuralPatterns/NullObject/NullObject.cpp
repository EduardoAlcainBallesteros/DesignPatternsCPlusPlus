#include "StructuralPatterns/NullObject/NullObject.hpp"
#include <iostream>
#include <format>

using LoggerBankAccount = DesignPatterns::GoF::StructuralPatterns::NullObject::LoggerBankAccount;
using ConsoleLogger = DesignPatterns::GoF::StructuralPatterns::NullObject::ConsoleLogger;
using BankAccount = DesignPatterns::GoF::StructuralPatterns::NullObject::BankAccount;

namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace NullObject {
				BankAccount::BankAccount(std::string name, int balance, std::shared_ptr<LoggerBankAccount> logger): m_name{ name }, m_balance{ balance }, m_logger{ logger }

				{
				}

				

				void BankAccount::deposit(int amount)
				{
					m_balance += amount;
					m_logger->info(std::format("Desposited {} Balance={}", amount, m_balance));
				}

				void BankAccount::withdraw(int amount)
				{
					if (m_balance > amount) {
						m_balance -= amount;
						m_logger->info(std::format("Withdraw {} Balance={}", amount, m_balance));
					}
					else {

						m_logger->warning(std::format("Desposited {} Balance={}", amount, m_balance));
					}
				}

				const int BankAccount::getBalance() const
				{
					return m_balance;
				}

				void ConsoleLogger::info(std::string str)
				{
					std::cout << str << std::endl;
				}
				void ConsoleLogger::warning(std::string str)
				{
					std::cout << "WARNING!! " << str << std::endl;
				}
				void NullObjectLogger::info(std::string str)
				{
					// https://learn.microsoft.com/en-us/cpp/intrinsics/noop?view=msvc-170&redirectedfrom=MSDN
					__noop;
				}
				void NullObjectLogger::warning(std::string str)
				{
					__noop;
				}
			}
		}
	}
}


