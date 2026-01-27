#include "BehaviourPatterns/ChainOfResponsability/ChainOfResponsability.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			
			namespace ChainOfResponsability {

				CreatureGame::CreatureGame(Game& game, std::string name, int attack, int defense) : m_game{ game }, m_name{ name }, m_attack{ attack }, m_defense{ defense }
				{
				}

				void CreatureGame::setAttack(int newValue)
				{
					m_attack = newValue;
				}

				void CreatureGame::setDefense(int newValue)
				{
					m_defense = newValue;
				}

				const int CreatureGame::getAttack() const
				{
					Query q{ m_name, Query::ArgumentType::attack,m_attack };
					m_game.queries(q);
					return q.getResult();
				}

				const std::string CreatureGame::getName() const {
					return m_name;
				}

				const int CreatureGame::getDefense() const
				{
					return m_defense;
				}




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

				Query::Query(std::string creatureName, ArgumentType argument, int result) : m_creatureName{ creatureName }, m_argument{ argument }, m_result{result}
				{
				}
				const int Query::getResult()const {
					return m_result;
				}
				const std::string Query::getCreatureName() const {
					return m_creatureName;
				}
				const DesignPatterns::GoF::BehaviourPatterns::ChainOfResponsability::Query::ArgumentType Query::getArgumentType() const {
					return m_argument;
				}
				void Query::setResult(int newValue) {
					m_result = newValue;
				}
				

				CreatureModifierGame::CreatureModifierGame(Game& game, CreatureGame& ref) : m_game{ game }, m_ref{ ref }
				{
				}

				DoubleAttackModifierGame::DoubleAttackModifierGame(Game& game, CreatureGame& ref) : CreatureModifierGame(game,ref)
				{
					m_conn=	m_game.queries.connect([&](Query& q) {
						if (q.getCreatureName() == ref.getName() && q.getArgumentType() == Query::ArgumentType::attack)
							q.setResult(q.getResult() * 2);
						});
				}

				DoubleAttackModifierGame::~DoubleAttackModifierGame()
				{
					m_conn.disconnect();
				}

}
		}
	}
}


