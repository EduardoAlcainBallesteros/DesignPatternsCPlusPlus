#pragma once
#include <iostream>

#include <string>
#include "CreationalPatterns/Prototype/Address.hpp"
#include "IDesignPatternsLibrayDll.hpp"
#include <boost/serialization/serialization.hpp>
#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Prototype {
				class DLL_EXPORTS  Contact {
				private:
					std::string name;
					Address* address;

					friend class boost::serialization::access;

					template <class archive>
					void save(archive& ar, const unsigned version) const
					{
						ar << name;
						ar << address;
					}

					template <class archive>
					void load(archive& ar, const unsigned version)
					{
						ar >> name;
						ar >> address;
					}

					BOOST_SERIALIZATION_SPLIT_MEMBER()
				public:
					Contact& operator=(const Contact& other);
					Contact();

					Contact(std::string name, Address* address);

					Contact(const Contact& other);

					~Contact() {
						delete address;
					}

					friend std::ostream& operator<<(std::ostream& os, const Contact& obj)
					{
						return os
							<< "name: " << obj.name
							<< " works at " << *obj.address; // note the star here
					}

					std::string getName();
					Address* getAddress();
					void setName(std::string newName);

				};
			}
		}
	}
}
