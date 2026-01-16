#include "Singleton/SingletonDatabase.hpp"
#include <filesystem>
// https://stackoverflow.com/questions/16049306/error-lnk2001-unresolved-external-symbol-private-static-class
//SingletonDatabase* SingletonDatabase::instance;
int SingletonDatabase::instance_count = 0;
SingletonDatabase::SingletonDatabase() {
	std::cout << "Init Database" << std::endl;
	// https://en.wikipedia.org/wiki/List_of_largest_cities

	 // Get the current execution path
	std::filesystem::path execPath = std::filesystem::current_path();

	// Construct a path relative to the execution path
	std::filesystem::path relPath = execPath / "data" / "capitals.txt";
	std::cout << "RelPath=" << relPath.string() << std::endl;

	std::ifstream ifs(relPath.string());
	std::string s, s2;

	while (std::getline(ifs, s)) {
		getline(ifs, s2);
		int pop = boost::lexical_cast<int>(s2);
		capitals[s] = pop;
	}
	instance_count++;
	/*for (const auto& elem : capitals) {
		std::cout << elem.first << " " << elem.second << std::endl;
	}*/
}


SingletonDatabase& SingletonDatabase::get_instance() {
	/*	if (instance == NULL) {
			instance = new SingletonDatabase;
		}
		return instance;*/
	// Only in C++ not in C# and Java
	static SingletonDatabase db;
	return db;
	}




int SingletonDatabase::get_population(const std::string& name)  {
	if (capitals.find(name) != capitals.end()) {
		return capitals[name];
	}else{
		return 0;

	}
}


