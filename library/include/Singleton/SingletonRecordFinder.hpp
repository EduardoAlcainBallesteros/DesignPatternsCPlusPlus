#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "Database.hpp"
#include "SingletonDatabase.hpp"



class DLL_EXPORTS SingletonRecordFinder {
public :
	int total_population(std::vector<std::string> names) {
		int result = 0;
		for (auto& name : names) {
			result += SingletonDatabase::get_instance().get_population(name);
		}
		return result;
	}
	int instances() {
		return SingletonDatabase::get_instance().getInstances();
	}
};
