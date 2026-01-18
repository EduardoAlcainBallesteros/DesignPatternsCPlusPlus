#include "CreationalPatterns/Prototype/Contact.hpp"

namespace DesignPatterns {
	namespace GoF {
		namespace CreationalPatterns {
			namespace Prototype {
                Contact& Contact::operator=(const Contact& other)
                {
                    if (this == &other)
                        return *this;
                    name = other.name;
                    address = other.address;
                    return *this;
                }

                Contact::Contact() : name(nullptr), address(nullptr)
                {
                } // required for serialization

                Contact::Contact(std::string name, Address* address)
                    : name{ name }, address{ address }
                {
                    //this->address = new Address{ *address };
                }

                Contact::Contact(const Contact& other)
                    : name{ other.name }
                    //, address{ new Address{*other.address} }
                {
                    address = new Address(
                        other.address->getStreetAddress(),
                        other.address->getCity(),
                        other.address->getSuite()
                    );
                }

                std::string Contact::getName() {
                    return name;
                }
                void Contact::setName(std::string newName) {
                    name = newName;
                }
                Address* Contact::getAddress() {
                    return address;
                }
				}
			}
		}
	}

