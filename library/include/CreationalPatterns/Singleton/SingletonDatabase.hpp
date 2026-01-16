#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/Singleton/Database.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Singleton {
				class DLL_EXPORTS SingletonDatabase : public Database {
				private:
					SingletonDatabase();

					std::map<std::string, int> m_capitals;


				public:
					// since c++11 
					// TO avoid that the compiler generates Copy Constructor
					SingletonDatabase(const SingletonDatabase& other) = delete;
					// Copy assigment
					void operator=(const SingletonDatabase& other) = delete;
					// Move assigment
					SingletonDatabase& operator=(SingletonDatabase&&) = delete;
					// Move constructor
					SingletonDatabase(SingletonDatabase&&) = delete;
					static int instance_count;

					// One concern is Thread safety if two threads call get_instance we might create two instances
					// Second concern is the delete there is no static delete
					static SingletonDatabase& get_instance();


					// Inherited via Database
					virtual int get_population(const std::string& name) override;
					int getInstances();
				};
			}
		}
	}
}

