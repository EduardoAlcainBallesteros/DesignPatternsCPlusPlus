#include "StructuralPatterns/Composite/Composite.hpp"
#include <iostream>
#include <format>
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Composite {
				// On the other hand, the std::vector class is typically implemented entirely in the <vector> 
				// header file, which means that the entire implementation is visible to the compiler when 
				// you include the header file. This allows the compiler to generate the template instantiation
				// for std::vector with any type parameter, without needing explicit instantiation.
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
				void Literal<TScalar>::collect(std::vector<TScalar>& vec) {
					vec.push_back(m_value);
				}
				template<typename TScalar>
				TScalar AddExpression<TScalar>::eval() {
					return m_leftExpression->eval() + m_rightExpression->eval();
				}
				template<typename TScalar>
				AddExpression<TScalar>::AddExpression(std::shared_ptr<Expression<TScalar>> leftExpression, std::shared_ptr<Expression<TScalar>> rightExpression) : m_leftExpression{ leftExpression } , m_rightExpression {rightExpression}
				{ }
				template<typename TScalar>
				void AddExpression<TScalar>::collect(std::vector<TScalar>& vec) {
					m_leftExpression->collect(vec);
					m_rightExpression->collect(vec);
				}
			}
		}
	}
}





