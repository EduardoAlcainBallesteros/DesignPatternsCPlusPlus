#include "BehaviourPatterns/Template/Template.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Template {
				Game::Game(int numberOfPlayers) : m_numberOfPlayers{numberOfPlayers} , m_currentPlayer{0}
				{
				}
				void Game::run()
				{
					start();
					while (!haveWinner()) {
						switchTurn();

					}
					std::cout << "Player:" << getWinner()<< " is the winner" << std::endl;
				}
				Chess::Chess() : Game(2), m_max_turns{ 20 }, m_turn{ 0 }, m_currentPlayer{0}
				{
				}
				void Chess::start()
				{
					std::cout << "Starts the match..." << std::endl;
				}
				bool Chess::haveWinner()
				{
					return m_turn == m_max_turns;
				}
				int Chess::getWinner()
				{
					return m_currentPlayer;
				}
				void Chess::switchTurn()
				{
					std::cout << "Tur"<<m_turn << " taken by player " << m_currentPlayer<< std::endl;
					m_turn++;
					m_currentPlayer = (m_currentPlayer + 1) % m_numberOfPlayers;
				}
			}
		}
	}
}


