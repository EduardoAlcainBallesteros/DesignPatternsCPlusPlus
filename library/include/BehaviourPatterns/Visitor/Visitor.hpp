#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Visitor {

				class Visitor;
				class DLL_EXPORTS Element {
				public:
					virtual ~Element() {}
					virtual void accept(Visitor& visitor) const =0;
				};
				class DLL_EXPORTS TextElement : public Element {
				public:
					virtual ~TextElement();
					TextElement(const std::string& str);
					const std::string getText() const;
					virtual void accept(Visitor& visitor)const =0;
				private :
					std::string m_text;
				};

				class DLL_EXPORTS Paragraph : public TextElement {
				public:
					virtual ~Paragraph();
					Paragraph(const std::string& str);
					virtual void accept(Visitor& visitor)const override;
				private:
					std::string m_text;
				};

				class DLL_EXPORTS ListItem : public TextElement {
				public:
					virtual ~ListItem() override;
					ListItem(const std::string& str);
					virtual void accept(Visitor& visitor)const override;
				private:
					std::string m_text;
				};

				// I have problems with 
				class DLL_EXPORTS ListVisitor : public Element {
				public:
					explicit ListVisitor(const std::initializer_list<ListItem>& _Ilist);
					const std::vector<ListItem>& operator()() const;
					virtual void accept(Visitor& visitor) const override;
				private:
					std::vector<ListItem> m_vec;
				};

				class DLL_EXPORTS Visitor {
				public:
					~Visitor() = default;
					virtual void visit(const Paragraph& p)=0;
					virtual void visit(const TextElement& p)=0;
					virtual void visit(const ListItem& p)=0;
					virtual void visit(const ListVisitor& p) = 0;
					
				};

				class DLL_EXPORTS HtmlVisitor : public Visitor {
				public:
					~HtmlVisitor();
					virtual void visit(const Paragraph& p)override;
					virtual void visit(const TextElement& p)override;
					virtual void visit(const ListItem& p)override;
					virtual void visit(const ListVisitor& p) override;
					const std::string str() const;
				private: 
					std::stringstream m_ss;
				};

				
			}
		}
	}
}

