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

				
				
			}
		}
	}
}

