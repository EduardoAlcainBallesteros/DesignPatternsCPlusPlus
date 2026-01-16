#include "gtest/gtest.h"
#include <memory>
#include "CreationalPatterns/Singleton/SingletonDatabase.hpp"
#include "CreationalPatterns/Singleton/Database.hpp"
#include "CreationalPatterns/Singleton/ConfigurableRecordFinder.hpp"
#include "CreationalPatterns/Singleton/SingletonRecordFinder.hpp"
// https://github.com/boost-ext/di
#include "di.hpp"
using Database = DesignPatterns::GoF::CreationalPatterns::Singleton::Database;
using ConfigurableRecordFinder = DesignPatterns::GoF::CreationalPatterns::Singleton::ConfigurableRecordFinder;
using SingletonDatabase = DesignPatterns::GoF::CreationalPatterns::Singleton::SingletonDatabase;
using SingletonRecordFinder = DesignPatterns::GoF::CreationalPatterns::Singleton::SingletonRecordFinder;

class DummyDatabase : public Database {
private:
	std::map<std::string, int> capitals;
public:
	DummyDatabase() {
		std::cout << "Init DummyDatabase" << std::endl;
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
	 // https://en.cppreference.com/w/cpp/thread/jthread.html
	 // https://en.cppreference.com/w/cpp/thread/jthread/join.html
	 TEST(Singleton, ThreadSafety) {
		 	
		 std::vector<std::string> names{ "Delhi", "Mexico" };
		 auto getTotalPopulation = [&]() {
			 SingletonRecordFinder rf;
			 int tp = rf.total_population(names);
			 EXPECT_EQ(tp, (28000000 + 21000000));
			 //std::cout << "Id:" << std::this_thread::get_id() <<std::endl;
			 EXPECT_EQ(1, rf.instances());
			 };

		 SingletonDatabase& sd = SingletonDatabase::get_instance();
		 constexpr int numTh = 10;
		 std::array<std::jthread,numTh> threads;
		 for (int i = 0; i < numTh; ++i) {
			 std::jthread accessDbThread(getTotalPopulation);
			 threads[i] = std::move(accessDbThread);
		 }
		
		 std::cout << "waiting for accessDbThreads to finish..." << std::endl;
		 // Wait for all threads to finish
		 std::for_each(std::begin(threads), std::end(threads), [](std::jthread& t) {
			 t.join();
			 });
	 }
	 // https://boost-ext.github.io/di/index.html
	 TEST(Singleton, DbDependencyInjection) {
		 using namespace boost;
		 auto injector = di::make_injector(di::bind<Database>.to<DummyDatabase>().in(di::singleton)

		 );
		 // https://boost-ext.github.io/di/user_guide.html#di_singleton
		 // you need the shared_ptr<...>
		 ASSERT_EQ(injector.create<std::shared_ptr<DummyDatabase>>(), injector.create<std::shared_ptr<DummyDatabase>>());



		 auto db = injector.create<std::shared_ptr<DummyDatabase>>();
		 ConfigurableRecordFinder rf{ *db };
		 // Uniform initialization
		 std::vector<std::string> names{ "alpha", "beta" };
		 int tp = rf.total_population(names);

		 EXPECT_EQ(tp, 3);
		 auto db2 = injector.create<std::shared_ptr<DummyDatabase>>();

		 ConfigurableRecordFinder rf2{ *db2 };
		 // Uniform initialization
		
		 tp = rf2.total_population(names);

		 EXPECT_EQ(tp, 3);
	 }
