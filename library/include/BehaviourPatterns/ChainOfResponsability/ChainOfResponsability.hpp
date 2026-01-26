#pragma once
#include <iostream>
#include <string>
#include <memory>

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

			}
		}
	}
}

