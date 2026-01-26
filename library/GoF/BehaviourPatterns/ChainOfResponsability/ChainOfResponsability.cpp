#include "BehaviourPatterns/ChainOfResponsability/ChainOfResponsability.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			
			namespace ChainOfResponsability {
				Creature::Creature(std::string name, int attack, int defense) : m_name{ name }, m_attack{ attack }, m_defense{ defense }
				{
				}

				void Creature::setAttack(int newValue)
				{
					m_attack = newValue;
				}

				void Creature::getDefense(int newValue)
				{
					m_defense = newValue;
				}

				const int Creature::getAttack() const
				{
					return m_attack;
				}

				const int Creature::getDefense() const
				{
					return m_defense;
				}
				
				CreatureModifier::CreatureModifier(Creature& ref) : m_ref {ref}, next {nullptr}
				{
				}

				DoubleAttackModifier::DoubleAttackModifier(Creature& ref) : CreatureModifier(ref)
				{
				}

				void CreatureModifier::add(CreatureModifier* cm)
				{
					if (next) next->add(cm);
					else {
						
						next = cm;
					}
				}

				IncreaseDefenseModifier::IncreaseDefenseModifier(Creature& ref) : CreatureModifier(ref)
				{
				}
				void IncreaseDefenseModifier::handle()
				{
					if (m_ref.getAttack() <= 2) {
						m_ref.getDefense(m_ref.getDefense() + 1);
					}
					CreatureModifier::handle();
				}

				void DoubleAttackModifier::handle()
				{
					m_ref.setAttack(m_ref.getAttack() * 2);
					CreatureModifier::handle();
				}

				void CreatureModifier::handle()
				{
					if (next) next->handle();
				}

			}
		}
	}
}


