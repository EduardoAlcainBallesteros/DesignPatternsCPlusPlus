#include "CreationalPatterns/Builder/PersonJobBuilder.hpp"


#include <iostream>
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				PersonJobBuilder::PersonJobBuilder(Person& person) : PersonBuilderBase{ person } {

				}
				PersonJobBuilder::Self& PersonJobBuilder::at(std::string company_name) {
					m_person.m_companyName = company_name;
					return *this;
				}

				PersonJobBuilder::Self& PersonJobBuilder::as_a(std::string post_code) {
					m_person.m_position = post_code;
					return *this;
				}

				PersonJobBuilder::Self& PersonJobBuilder::earning(int annual_income) {
					m_person.m_annualIncome = annual_income;
					return *this;
				}
			}
		}
	}
}
