#pragma once
#include <iostream>
#include <string>
#include <memory>

#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace NullObject {
				
				class DLL_EXPORTS LoggerBankAccount {
				public:
					virtual void info(std::string str) =0;
					virtual void warning(std::string str) = 0;
				};
				
				class DLL_EXPORTS ConsoleLogger : public LoggerBankAccount {
				public:
					virtual void info(std::string str) override;
					virtual void warning(std::string str)override;
				};
				class DLL_EXPORTS NullObjectLogger : public LoggerBankAccount {
				public:
					virtual void info(std::string str) override;
					virtual void warning(std::string str)override;
				};
				
                class DLL_EXPORTS BankAccount {
				private: 
					std::string m_name;
					int m_balance;
					std::shared_ptr<LoggerBankAccount> m_logger;
                public: 
					BankAccount(std::string m_name, int balance, std::shared_ptr<LoggerBankAccount> logger);
					void deposit(int amount);
					void withdraw(int amount);
					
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

