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


				BankAccountUndo::BankAccountUndo(std::string name, int balance) : m_name{ name }, m_balance{ balance }
				{
					m_snapshoots.push_back(std::make_shared<Memento>(m_balance));
					m_current = 0;
				}
				std::shared_ptr<Memento> BankAccountUndo::deposit(int amount)
				{

					m_balance += amount;
					std::cout << std::format("Desposited {} Balance={}", amount, m_balance) << std::endl;
					auto newSnapshoot = std::make_shared<Memento>(m_balance);
					m_snapshoots.push_back(newSnapshoot);
					m_current++;
					return newSnapshoot;
				}

				void BankAccountUndo::restore(std::shared_ptr<Memento>& memento) {
					if (memento) {
						m_balance = memento->m_balance;
						m_snapshoots.push_back(memento);
						m_current++;
					}
				}

				std::shared_ptr<Memento> BankAccountUndo::undo()
				{
					
					if (m_current > 0) {
						--m_current;
						auto m = m_snapshoots[m_current];					
						m_balance = m->m_balance;					
					}
					
					return {};
				}
				std::shared_ptr<Memento> BankAccountUndo::redo() {
					if (m_current +1 < m_snapshoots.size()) {
						++m_current;
						auto m = m_snapshoots[m_current];
						m_balance = m->m_balance;
						return m;
					}
					return {};
				}

				const int BankAccountUndo::getBalance() const {
					return m_balance;
				}

			}
		}
	}
}


