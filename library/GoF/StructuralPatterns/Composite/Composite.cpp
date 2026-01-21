#include "StructuralPatterns/Composite/Composite.hpp"
#include <iostream>
#include <format>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Composite {
				template class Literal<float>;
				template class AddExpression<float>;
				
				template<typename TScalar>
				TScalar Literal<TScalar>::eval() {
					return m_value;
				}
				template<typename TScalar>
				Literal<TScalar>::Literal(TScalar value) : m_value{ value }
				{

				}
				template<typename TScalar>
				TScalar AddExpression<TScalar>::eval() {
					return m_leftExpression->eval() + m_rightExpression->eval();
				}
				template<typename TScalar>
				AddExpression<TScalar>::AddExpression(std::shared_ptr<Expression<TScalar>> leftExpression, std::shared_ptr<Expression<TScalar>> rightExpression) : m_leftExpression{ leftExpression } , m_rightExpression {rightExpression}
				{ }
			}
		}
	}
}





