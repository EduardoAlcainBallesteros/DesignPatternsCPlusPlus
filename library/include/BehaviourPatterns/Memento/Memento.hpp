#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Memento {
				constexpr int LIMIT = -500;

				class DLL_EXPORTS Memento {
				private:
					int m_balance;
				public:
					Memento(const int balance);
					friend class BankAccount;
					friend class BankAccountUndo;
				};

				class DLL_EXPORTS BankAccount {
				private:
					std::string m_name;
					int m_balance;
					
				public:
					BankAccount(std::string m_name, int balance);
					Memento deposit(int amount);
					void restore(const Memento& memento);

					friend std::ostream& operator<<(std::ostream& os, const BankAccount& user) {
						os << "FirstName:" << user.m_name << " [" << user.m_balance << "]";
						return os;
					}
					const int getBalance() const;


				};

				class DLL_EXPORTS BankAccountUndo {
				private:
					std::string m_name;
					int m_balance;
					std::vector<std::shared_ptr<Memento>> m_snapshoots;
					int m_current;

				public:
					BankAccountUndo(std::string m_name, int balance);
					std::shared_ptr<Memento> deposit(int amount);
					void restore(std::shared_ptr<Memento>& memento);
					std::shared_ptr<Memento> undo();
					std::shared_ptr<Memento> redo();

					friend std::ostream& operator<<(std::ostream& os, const BankAccountUndo& user) {
						os << "balance: " << user.m_balance ;
						return os;
					}
					const int getBalance() const;


				};

				
			}
		}
	}
}

