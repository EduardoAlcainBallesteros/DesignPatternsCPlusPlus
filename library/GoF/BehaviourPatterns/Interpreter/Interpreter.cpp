#include "BehaviourPatterns/Interpreter/Interpreter.hpp"
#include <iostream>
#include <format>


namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Interpreter {
				Token::Token(TokenType tokenType, std::string text) : m_type{tokenType}, m_text{text}
				{
				}

				const Token::TokenType Token::getType() const {
					return m_type;
				}
				const std::string Token::getText() const {
					return m_text;
				}

				std::vector<Token> Lex::lex(std::string str) {
					std::vector<Token> tokens;
					std::stringstream m_ss;
					std::cout << str << std::endl;
					for (size_t i = 0; i < str.length(); ++i) {
						//std::cout << "i="<< i << " "<< str[i] << std::endl;
						switch (str[i])
						{
						case '+':
							tokens.push_back({ Token::TokenType::plus,std::format("{}",str[i]) });
							break;
						case '-':
							tokens.push_back({ Token::TokenType::minus,std::format("{}",str[i]) });
							break;
						case '(':
							//std::cout << "JUloa" << std::endl;
							tokens.push_back({ Token::TokenType::lparenthesis,std::format("{}",str[i]) });
							break;
						case ')':
							tokens.push_back({ Token::TokenType::rparenthesis,std::format("{}",str[i]) });
							break;
						default:
							std::stringstream ss;
							ss << str[i];
							for (size_t j = i+1; j < str.length(); ++j) {
								if (isdigit(str[j])) {
									ss << str[j];
									i++;
								}
								else {
									tokens.push_back({ Token::TokenType::integer,ss.str() });
									break;
								}
							}
							break;
						}
						
					}
					return tokens;
				}
				IntegerElement::IntegerElement(const int value) : m_value {value}
				{
				}
				int IntegerElement::eval()const 
				{
					return m_value;
				}
				int BinaryOperation::eval() const {

					if (m_type == addition)
						return m_lhs->eval() + m_rhs->eval();
					return m_lhs->eval() - m_rhs->eval();

				}
				std::shared_ptr<Element>& BinaryOperation::getLhs()  {
					return m_lhs;
				}
				std::shared_ptr<Element>& BinaryOperation::getRhs()  {
					return m_rhs;
				}

				const BinaryOperation::Type BinaryOperation::getType() const {
					return m_type;
				}
				void BinaryOperation::setType(Type newType) {
					m_type = newType;
				}

				std::shared_ptr<Element> HandmadeParser::parse(const std::vector<Token>& tokens)
				{
					auto result = std::make_unique<BinaryOperation>();
					bool have_lhs = false;
					for (size_t i = 0; i < tokens.size(); i++)
					{
						auto token = tokens[i];
						switch (token.getType())
						{
						case Token::integer:
						{
							int value = boost::lexical_cast<int>(token.getText());
							auto integer = std::make_shared<IntegerElement>(value);
							if (!have_lhs) {
								result->getLhs() = integer;
								have_lhs = true;
							}
							else result->getRhs() = integer;
						}
						break;
						case Token::plus:
							result->setType(BinaryOperation::addition);
							break;
						case Token::minus:
							result->setType(BinaryOperation::subtraction);
							break;
						case Token::lparenthesis:
						{
							int j = i;
							for (; j < tokens.size(); ++j)
								if (tokens[j].getType() == Token::rparenthesis)
									break; // found it!

							std::vector<Token> subexpression(&tokens[i + 1], &tokens[j]);
							auto element = parse(subexpression);
							if (!have_lhs)
							{
								result->getLhs() = element;
								have_lhs = true;
							}
							else result->getRhs() = element;
							i = j; // advance
						}
						break;
						}
					}
					return result;
				}
			}
		}
	}
}


