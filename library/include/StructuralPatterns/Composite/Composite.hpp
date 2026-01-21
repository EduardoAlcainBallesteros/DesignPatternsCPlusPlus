#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Composite {
				template<typename TScalar>
				class DLL_EXPORTS Expression {
				public:
					virtual TScalar eval() =0;
					virtual void collect(std::vector<TScalar>& vec)=0;
				};

				template<typename TScalar>
				class DLL_EXPORTS Literal :public Expression<TScalar> {
				private:
					TScalar m_value;
				public:
					Literal(TScalar value);
					virtual TScalar eval() override;
					virtual void collect(std::vector<TScalar>& vec) override;
				};
				template<typename TScalar>
				class DLL_EXPORTS AddExpression :public Expression<TScalar> {
				private:
					std::shared_ptr<Expression<TScalar>> m_leftExpression;
					std::shared_ptr<Expression<TScalar>> m_rightExpression;
				public:
					AddExpression(std::shared_ptr<Expression<TScalar>> leftExpression, std::shared_ptr<Expression<TScalar>> rightExpression);
					virtual TScalar eval() override;
					virtual void collect(std::vector<TScalar>& vec) override;
				};

				
			}
		}
	}
}

