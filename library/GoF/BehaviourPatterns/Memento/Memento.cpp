#include "BehaviourPatterns/Memento/Memento.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Memento {
				BankAccount::BankAccount(std::string name, int balance) : m_name{name}, m_balance{balance}
				{
				}
				Memento BankAccount::deposit(int amount)
				{
					
					m_balance += amount;
					std::cout << std::format("Desposited {} Balance={}", amount, m_balance)<<std::endl;
					return { m_balance };
				}

				void BankAccount::restore(const Memento& memento) {
					m_balance = memento.m_balance;
				}

				const int BankAccount::getBalance() const {
					return m_balance;
				}

			
		
				Memento::Memento(const int balance) : m_balance{balance}
				{
				}

			}
		}
	}
}


