#pragma once
#include <iostream>
#include <ostream>
#include <memory>
#include <vector>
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
					Size size;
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
					// Important the & because otherwise  error C2259: 'ISpecification<T>': cannot instantiate abstract class
					ISpecification<T>& first;
					ISpecification<T>& second;
					explicit AndSpecification(ISpecification<T>& first, ISpecification<T>& second) : first{ first }, second{ second } {
					}


					// Inherited via ISpecification
					virtual bool evalCondition(Product* item) override
					{

						return first.evalCondition(item) && second.evalCondition(item);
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
					
				};

			}
		}
	}
}

