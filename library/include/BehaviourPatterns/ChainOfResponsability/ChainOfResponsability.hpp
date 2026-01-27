#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <boost/signals2.hpp>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			
			namespace ChainOfResponsability {
				
				class DLL_EXPORTS Creature {
				private:
					std::string m_name;
					int m_attack;
					int m_defense;
				public:
					Creature(std::string m_name, int m_attack, int m_defense);
					friend std::ostream& operator<<(std::ostream& os, const Creature& creature) {
						os << creature.m_name << " attack:" << creature.m_attack << " defense:" << creature.m_defense << std::endl;
						return os;
					}
					const int getAttack() const;
					const int getDefense() const;
					void setAttack(int newValue);
					void getDefense(int newValue);
				};
				class DLL_EXPORTS CreatureModifier {
				private:
					CreatureModifier* next;
				public :
					explicit CreatureModifier(Creature& ref);
					~CreatureModifier() = default;
					void add(CreatureModifier* cm);
					virtual void handle();
				protected:
					Creature& m_ref;
				};


				class DLL_EXPORTS DoubleAttackModifier :public CreatureModifier {
				private:
					CreatureModifier* next;
				public:
					explicit DoubleAttackModifier(Creature& ref);
					~DoubleAttackModifier() = default;
					void add(CreatureModifier* cm);
					virtual void handle() override;
				
				};

				class DLL_EXPORTS IncreaseDefenseModifier :public CreatureModifier {
				private:
					CreatureModifier* next;
				public:
					explicit IncreaseDefenseModifier(Creature& ref);
					~IncreaseDefenseModifier() = default;
					void add(CreatureModifier* cm);
					virtual void handle() override;

				};
				class Query {
				public: 
					enum ArgumentType { attack, defense };
				private:
					std::string m_creatureName;
					ArgumentType  m_argument;
					int m_result;
				public:
					explicit Query(std::string creatureName, ArgumentType argument, int result);
					const int getResult() const;
					void setResult(int newValue) ;
					const std::string getCreatureName() const;
					const ArgumentType getArgumentType() const;
				};

				class DLL_EXPORTS Game {
				public:
					boost::signals2::signal<void(Query&)> queries;
				};

				class DLL_EXPORTS CreatureGame {
				private:
					Game& m_game;
					std::string m_name;
					int m_attack;
					int m_defense;
				public:
					CreatureGame(Game & game, std::string name, int attack, int defense);
					friend std::ostream& operator<<(std::ostream& os, const CreatureGame& creature) {
						os << creature.m_name << " attack:" << creature.getAttack() << " defense:" << creature.m_defense << std::endl;
						return os;
					}
					const int getAttack() const;
					const std::string  getName() const;
					const int getDefense() const;
					void setAttack(int newValue);
					void setDefense(int newValue);
				};

				class DLL_EXPORTS CreatureModifierGame {
	
					
				public:
					explicit CreatureModifierGame(Game & game,CreatureGame& ref);
					~CreatureModifierGame() = default;
					/*void add(CreatureModifier* cm);
					virtual void handle();*/
				protected:
					CreatureGame& m_ref;
					Game& m_game;
				};


				class DLL_EXPORTS DoubleAttackModifierGame :public CreatureModifierGame {
	
					private:
						boost::signals2::connection m_conn;
					
				public:
					explicit DoubleAttackModifierGame(Game& game, CreatureGame& ref);
					~DoubleAttackModifierGame();
					/*void add(CreatureModifierGame* cm);
					virtual void handle() override;*/

				};

			}
		}
	}
}

