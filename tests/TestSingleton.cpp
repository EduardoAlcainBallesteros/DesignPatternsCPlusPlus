#include "gtest/gtest.h"
#include "Singleton/SingletonDatabase.hpp"
#include "Singleton/Database.hpp"
#include "Singleton/ConfigurableRecordFinder.hpp"
#include "Singleton/SingletonRecordFinder.hpp"


class DummyDatabase : public Database {
private:
	std::map<std::string, int> capitals;
public:
	DummyDatabase() {
		capitals["alpha"] = 1;
		capitals["beta"] = 2;
		capitals["gamma"] = 3;
	}


	// Inherited via Database
	int get_population(const std::string& name) override {
		if (capitals.find(name) != capitals.end()) {
			return capitals[name];
		}
		else {
			return 0;

		}
	}

};


	 TEST(Singleton, SingletonTotalPopulationTests) {
			SingletonRecordFinder rf;
		
		
			std::vector<std::string> names{ "Delhi", "Mexico" };
			int tp = rf.total_population(names);
		
			EXPECT_EQ(tp, (28000000 + 21000000));
}


	 TEST(Singleton, DependandTotalPopulationTest) {
		 DummyDatabase db{};

		 ConfigurableRecordFinder rf{ db };
		 // Uniform initialization
		 std::vector<std::string> names{ "alpha", "beta" };
		 int tp = rf.total_population(names);

		 EXPECT_EQ(tp, 3);
	 }


	 TEST(Singleton, DeleteConstructorAndOperators) {
		 SingletonDatabase& sd = SingletonDatabase::get_instance();
		/* SingletonDatabase sd1 = sd;
		 SingletonDatabase sd2 = std::move(sd);
		 SingletonDatabase sd3(std::move(sd));
		 SingletonDatabase sd4(sd);*/

		
	 }
