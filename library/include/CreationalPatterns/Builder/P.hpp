#pragma once
#include <iostream>


#include <vector>

#include <boost/lexical_cast.hpp>
#include "IDesignPatternsLibrayDll.hpp"
#include "CreationalPatterns/Builder/Tag.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				

				// Builder Composite for person
				class DLL_EXPORTS P : public Tag {
				public:
					explicit P(const std::string& text)
						: Tag{ "p", text } {}	

					P(std::initializer_list<Tag> children)
						: Tag("p", children) {}
				};

				class DLL_EXPORTS IMG : public Tag
					{
					public:
						explicit IMG(std::string  url)
						 : Tag{ "img", "" }
						 {
						 attributes.push_back(std::make_pair("src", url ));
						 }
						/*Tag operator()() {
							return *this;
						}*/
					 };
			}
		}
	}
}

