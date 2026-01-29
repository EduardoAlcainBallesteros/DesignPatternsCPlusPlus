#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <memory>
#include <vector>
#include <map>
#include "IDesignPatternsLibrayDll.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Strategy {
				enum class DLL_EXPORTS Outputformat
				{
					Markdown,
					Html
				};
				class DLL_EXPORTS ListStrategy {
				public:
					virtual ~ListStrategy() {}
					virtual void start(std::stringstream& ss)=0;
					virtual void end(std::stringstream& ss) = 0;
					virtual void addListItem(std::stringstream& ss, const std::string & str) = 0;
					
				}; 

				class DLL_EXPORTS MarkdownListStrategy : public ListStrategy {
				public:
					virtual ~MarkdownListStrategy();
					virtual void start(std::stringstream& ss) override;
					virtual void end(std::stringstream& ss) override;
					virtual void addListItem(std::stringstream& ss, const std::string& str) override;

				};

				class DLL_EXPORTS HtmlListStrategy : public ListStrategy {
				public:
					virtual ~HtmlListStrategy();
					virtual void start(std::stringstream& ss) override;
					virtual void end(std::stringstream& ss) override;
					virtual void addListItem(std::stringstream& ss, const std::string& str) override;

				};
				class DLL_EXPORTS TextProcessor {
				public: 
					void appendList(const std::vector<std::string> items);
					void setOutputFormat(Outputformat format);
					void clear();
					std::string str() const;
				private:
					std::stringstream m_ss;
					Outputformat m_currentFormat;
					std::map< Outputformat, std::unique_ptr<ListStrategy>> m_strategies;
				};
				template< typename LS>
				class DLL_EXPORTS TextProcessorExpplicit {
				public:
					TextProcessorExpplicit();
					void appendList(const std::vector<std::string> items);
					
					void clear();
					std::string str() const;
				private:
					std::stringstream m_ss;
					
					std::unique_ptr<ListStrategy> m_listStrategy;
				};
			}
		}
	}
}

