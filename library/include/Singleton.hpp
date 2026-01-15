#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"


class DLL_EXPORTS  Database  {
public:
	virtual int get_population(const std::string& name) = 0;
};
class DLL_EXPORTS SingletonDatabase : public Database {
private:
	SingletonDatabase();/* {
		std::cout << "Init Database" << std::endl;
		std::ifstream ifs("capitals.txt");
		std::string s, s2;

		while (std::getline(ifs, s)) {
			getline(ifs, s2);
			int pop = boost::lexical_cast<int>(s2);
			capitals[s] = pop;
		}
	}*/

	std::map<std::string, int> capitals;
	//static SingletonDatabase* instance;
	
public :
	// since c++11 
	// TO avoid that the compiler generates Copy Constructor
	SingletonDatabase(const SingletonDatabase& other) = delete;
	static int instance_count;
	void operator=(const SingletonDatabase& other) = delete;
	// One concern is Thread safety if two threads call get_instance we might create two instances
	// Second concern is the delete there is no static delete
	static SingletonDatabase& get_instance();/* {
		if (instance == NULL) {
			instance = new SingletonDatabase;
		}
		return instance;
	}*/


	// Inherited via Database
	virtual int get_population(const std::string& name) override;

};



class DLL_EXPORTS SingletonRecordFinder {
public :
	int total_population(std::vector<std::string> names) {
		int result = 0;
		for (auto& name : names) {
			result += SingletonDatabase::get_instance().get_population(name);
		}
		return result;
	}
};

class DLL_EXPORTS ConfigurableRecordFinder {
public:
	explicit ConfigurableRecordFinder(Database& db_) : db{ db_ } {

	}

	int total_population(std::vector<std::string> names) {
		int result = 0;
		for (auto& name : names) {
			result += db.get_population(name);
		}
		return result;
	}
	// Ampersand because we cannot instatiate abstract class
	Database& db;
};