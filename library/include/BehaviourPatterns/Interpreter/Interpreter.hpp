#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <sstream>
#include <cctype>
#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Interpreter {
				
				class DLL_EXPORTS Token {
				
					
				public:
					enum  TokenType
					{
						integer, plus, minus, lparenthesis, rparenthesis
					};
					
					Token(TokenType tokenType, std::string text);
					

					friend std::ostream& operator<<(std::ostream& os, const Token& user) {
						os <<  "'" << user.m_text<< "'";
						return os;
					}
					const TokenType getType() const;
					const std::string getText() const;

				private:
					TokenType m_type;
					std::string m_text;
				};

				class DLL_EXPORTS Lex {
				public: 
					std::vector<Token> lex(std::string str);
				};

				class DLL_EXPORTS Element {
				public:
					virtual ~Element() {}
					virtual int eval() const =0;
				};

				class DLL_EXPORTS IntegerElement : public Element {
				private:
					int m_value;
				public:
					explicit IntegerElement(const int value);
					virtual int eval() const override;
				};

				

				class DLL_EXPORTS BinaryOperation : public Element
				{
				public:
					enum Type { addition, subtraction };
					virtual int eval()const	 override;
					std::shared_ptr<Element>& getLhs();
					std::shared_ptr<Element>& getRhs();
					const Type getType() const;
					void setType(Type newType);
				private:
					Type m_type;
					std::shared_ptr<Element> m_lhs, m_rhs;
				
				};

				class DLL_EXPORTS HandmadeParser{
				public:
					std::shared_ptr<Element> parse(const std::vector<Token>& tokens);
				};

				
			}
		}
	}
}

