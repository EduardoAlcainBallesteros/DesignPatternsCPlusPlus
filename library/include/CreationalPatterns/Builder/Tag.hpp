#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Builder {
				
				// Builder Composite for person
				class DLL_EXPORTS Tag {
				public:
					std::string name;
					std::string text;
					std::vector<Tag> children;
					std::vector<std::pair<std::string, std::string>> attributes;
					std::string ToString() const {
						std::stringstream ss;

						ss << "<" << name;
						for (const auto& att : attributes) {
							ss << " " << att.first << "=\"" << att.second << "\"";
						}
						if (children.size() == 0 && text.length() == 0) {
							ss << "/>" << std::endl;
						}
						else {
							ss << "/>" << std::endl;
							if (text.length()) {
								ss << text << std::endl;
							}
							for (const auto& child : children) {
								ss << child.ToString();
								
							}
							ss << "</" << name << ">" << std::endl;
						}

						return ss.str();
					}

				protected:
					Tag(const std::string & name, const std::string & text)
						: name{ name }, text{ text } {}
					Tag(const std::string& name, const std::vector<Tag>&
						children)
						 : name{ name }, children{ children } {}
						
					friend std::ostream& operator<<(std::ostream& os,
						const Tag& tag)
					{
						os << "<" << tag.name;
						for (const auto& att : tag.attributes) {
							os << " " << att.first << "=\"" << att.second << "\"";
						}
						if (tag.children.size() == 0 && tag.text.length() == 0) {
							os << "/>" << std::endl;
						}
						else {
							os << "/>" << std::endl;
							if (tag.text.length()) {
								os << tag.text << std::endl;
							}
							for (const auto& child : tag.children) {
								os << child;
							}
							os << "</" << tag.name << ">" << std::endl;
						}
						return os;
					}
				};
			}
		}
	}
}

