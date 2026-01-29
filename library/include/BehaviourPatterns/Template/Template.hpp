#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Template {
				
				class DLL_EXPORTS Game {
				public:
					explicit Game(int numberOfPlayers);
					
					void run();
				protected:
					int m_currentPlayer;
					int m_numberOfPlayers;
					virtual void start() = 0;
					virtual bool haveWinner() = 0;
					virtual int getWinner() = 0;
					virtual void switchTurn() = 0;
				};

				class DLL_EXPORTS Chess : public Game {
				private:
					int m_max_turns;
					int m_turn;
					int m_currentPlayer;
				public:
					Chess();
				protected:
					virtual void start() override;
					virtual bool haveWinner() override;
					virtual int getWinner() override;
					virtual void switchTurn() override;
				};
			}
		}
	}
}

