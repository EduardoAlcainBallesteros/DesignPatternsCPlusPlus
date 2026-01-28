#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "IDesignPatternsLibrayDll.hpp"
// https://www.boost.org/doc/libs/latest/libs/iterator/doc/index.html
namespace DesignPatterns {
	namespace GoF {
		namespace BehaviourPatterns {
			namespace Iterator {

                template< typename T>
                class DLL_EXPORTS Node {
                public:


                    explicit Node(const T& value)
                        : m_value(value), m_left{ nullptr }, m_right{ nullptr }, m_parent{ nullptr }
                    {
                    }
                    explicit Node(const T& value, Node<T>* parent)
                        : m_value(value), m_left{ nullptr }, m_right{ nullptr }, m_parent{ parent }
                    {
                    }

                    Node(const T& value, Node<T>* const left, Node<T>* const right)
                        : m_value(value),
                        m_left(left),
                        m_right(right)
                    {
                        
                        this->m_left->m_parent = this->m_right->m_parent = this;
                    }


                    ~Node()
                    {
                        if (m_left) delete m_left;
                        if (m_right) delete m_right;
                    }
                    const T& getValue() const {
                        return m_value;
                    }
                    void setValue(const T& value) {
                        m_value = value;
                    }
                    void setRight(Node<T>* right) {
                        m_right = right;
                    }
                    void setLeft(Node<T>* left) {
                        m_left = left;
                    }
                    Node<T>* getRight() {
                        return m_right;
                    }
                    Node<T>* getLeft() {
                        return m_left;
                    }
                    Node<T>* getParent() {
                        return m_parent;
                    }
                private:
                    // Pre-C++11 compatibility: 
                    T m_value = T();
                    Node<T>* m_left;
                    Node<T>* m_right;
                    Node<T>* m_parent;
                };

                template <typename T>
                class DLL_EXPORTS BinaryTree
                {
                public:
                    BinaryTree(const T& value) : m_root{ new Node(value) }
                    {

                    }
                    Node<T>* addElementLeft(const T& value, Node<T>* parent = nullptr) {

                        Node<T>* realParent = parent;
                        if (!realParent) {
                            realParent = m_root;
                        }
                        Node<T>* newNode = new Node<T>(value, realParent);

                        realParent->setLeft(newNode);
                        return newNode;

                    }
                    Node<T>* addElementRight(const T& value, Node<T>* parent = nullptr) {
                        Node<T>* realParent = parent;
                        if (!realParent) {
                            realParent = m_root;
                        }
                        Node<T>* newNode = new Node<T>(value, realParent);
                        realParent->setRight(newNode);
                        return newNode;

                    }

                    // he Preorder Traversal visits the nodes in the following order: Root, Left, Right. 
                    template <typename U>
                    struct PreOrderIterator
                    {
                        Node<U>* current;

                        explicit PreOrderIterator(Node<U>* current)
                            : current(current)
                        {
                        }

                        bool operator!=(const PreOrderIterator<U>& other)
                        {
                            return current != other.current;
                        }



                        // no continuations in C++ (unlike C#)
                        PreOrderIterator<U>& operator++()
                        {

                            if (current->getLeft())
                            {
                                current = current->getLeft();
                               
                            }
                            else
                            {
                                if (current->getRight())
                                {
                                    current = current->getRight();
                                }
                                else {
                                    Node<T>* p = current->getParent();
                                    while (p && (current == p->getRight() || !p->getRight()))
                                    {
                                        current = p;
                                        p = p->getParent();

                                    }
                                    if (p) {
                                        current = p->getRight();
                                    }
                                    else {
                                        current = nullptr;
                                    }

                                }

                            }
                            
                            return *this;
                        }

                        Node<U>& operator*() {
                            return *current;
                        }
                    };
                    typedef PreOrderIterator<T> iterator;

                    iterator end()
                    {
                        return iterator{ nullptr };
                    }

                    iterator begin()
                    {
                        Node<T>* n = m_root;

                        /* if (n)
                             while (n->getLeft())
                                 n = n->getLeft();*/
                        return iterator{ n };
                    }



                private:
                    Node<T>* m_root;


                };
			
			}
		}
	}
}

