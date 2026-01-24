#pragma once
#include <iostream>
#include <ostream>
#include <memory>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>
#include "IDesignPatternsLibrayDll.hpp"
class PersonBuilder;
namespace DesignPatterns {
	namespace GoF {
		namespace StructuralPatterns {
			namespace Composite {
				
				enum class DLL_EXPORTS Color { Red, Green, Blue };
				enum class DLL_EXPORTS Size { Small, Medium, Large };

				class DLL_EXPORTS Product {
					
				public:
				
					std::string name;
					Color color;
					Size size;

					friend std::ostream& operator<<(std::ostream& os, const Product & product) {
						
						os << product.name << " " << static_cast<int>(product.color) << " " << static_cast<int>(product.size);
						return os;
					}
				};
				template <typename TObject> 
				class DLL_EXPORTS ISpecification {
				public:
					virtual bool evalCondition(TObject* item) = 0;
				};

				template <typename TObject> class DLL_EXPORTS IFilter {
				public:
					virtual std::vector<TObject*> filter(std::vector<TObject*> items, ISpecification<TObject>& spec) = 0;
					virtual std::vector<TObject*> filterOptimized(std::vector<TObject*> items, ISpecification<TObject>& spec) = 0;
				};
				

				class DLL_EXPORTS ColorSpecification : public ISpecification<Product>
				{
				public:
					Color color;
					explicit ColorSpecification(const Color color) : color{ color } {
					}


					// Inherited via ISpecification
					virtual bool evalCondition(Product* item) override
					{

						return color == item->color;
					}

				};

				class DLL_EXPORTS SizeSpecification : public ISpecification<Product>
				{
				private:
					Size size;
				public:
					explicit SizeSpecification(const Size size) : size{ size } {
					}


					// Inherited via ISpecification
					virtual bool evalCondition(Product* item) override
					{

						return size == item->size;
					}

				};
				template <typename T>
				class DLL_EXPORTS AndSpecification :  public ISpecification<T>
				{
				private:
					// Important the & because otherwise  error C2259: 'ISpecification<T>': cannot instantiate abstract class
					std::shared_ptr<ISpecification<T>>  m_first;
					std::shared_ptr<ISpecification<T>> m_second;
				public:

					explicit AndSpecification(std::shared_ptr<ISpecification<T>>  first, std::shared_ptr<ISpecification<T>> second) : m_first{ first }, m_second{ second } {
					}


					// Inherited via ISpecification
					virtual bool evalCondition(Product* item) override
					{

						return m_first->evalCondition(item) && m_second->evalCondition(item);
					}

				};

			


				class DLL_EXPORTS ProductFilter : public IFilter<Product> {
					using Items = std::vector<Product*>;
				public:
					virtual Items filter(Items items, ISpecification<Product>& spec) override {
						Items result;
						for (auto& i : items) {
							if (spec.evalCondition(i)) {
								result.push_back(i);
							}
						}
						return result;
					}

					virtual Items filterOptimized(Items items, ISpecification<Product>& spec) override {
						Items result;
						auto f = std::begin(items);
						auto f1 = std::end(items);
						std::copy_if(std::begin(items), std::end(items), std::back_inserter(result), [&](Product* product) {
							return spec.evalCondition(product);
							});
						/*std::copy_if(std::begin(items), std::end(items), std::back_inserter(result), [&](Product * p){
							{
								return spec.evalCondition(p);
							};*/
					
						return result;
					}

					
				};

				class DLL_EXPORTS ProductFilterFunction {
				public:
					std::vector<Product*> filter(const std::vector<Product*>& products, std::function<bool(Product*)> func)
					{

						std::vector<Product*> filtered;
						std::copy_if(std::begin(products), std::end(products), std::back_inserter(filtered), func);

						return filtered;
					}

					template <typename T, typename MemberType>
					std::vector<Product*> filterByMemberType(T t, MemberType mt, std::vector<Product*> prod)
					{
						return filter(prod, [&t, mt](Product* p)
							{
								//	std::cout << "Check " << t << " " << p->*mt << std::endl;
								return p->*mt == t;
							}
						);
					}

					template <typename T1, typename T2, typename MemberType1, typename MemberType2>
					std::vector<Product*> filterAndByMemberType(T1 t1, T2 t2, MemberType1 mt1, MemberType2 mt2, std::vector<Product*> prod)
					{
						return filter(prod, [&t1, &t2, mt1, mt2](Product* p)
							{
								return p->*mt1 == t1 && p->*mt2 == t2;
							}
						);
					}
				};

			}
		}
	}
}

