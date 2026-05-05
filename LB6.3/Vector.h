//Vector.h
#pragma once
#include <iostream>
#include <cmath>
#include <stdexcept>

using namespace std;

class NullIterator {};

class Vector
{
public:
    typedef double value_type;
    typedef size_t size_type;

    class iterator;

    // конструктори, копіювання, присвоєння
    Vector();
    Vector(size_type n);
    Vector(const value_type& val, size_type n);
    Vector(const Vector& r);
    ~Vector();

    Vector& operator=(const Vector& r);

    // ітератори
    iterator begin() const;
    iterator end() const;

    // розміри
    bool empty() const { return count == 0; }
    size_type size() const { return count; }

    // доступ до елементів
    value_type& operator[](size_type index);
    const value_type& operator[](size_type index) const;

    // математичні операції за завданням
    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    value_type operator*(const Vector& other) const;
    Vector operator*(value_type scalar) const;
    Vector operator/(value_type scalar) const;

    // евклідова норма та порівняння
    double Norm() const;
    bool operator==(const Vector& other) const;
    bool operator!=(const Vector& other) const;
    bool operator>(const Vector& other) const;
    bool operator<(const Vector& other) const;

private:
    value_type* data;
    size_type count;

public:
    class iterator
    {
        friend class Vector;
        value_type* elem;

    public:
        // конструктори ітератора
        iterator() : elem(nullptr) {}
        iterator(value_type* ptr) : elem(ptr) {}
        iterator(const iterator& it) : elem(it.elem) {}

        // порівняння ітераторів
        bool operator==(const iterator& it) const { return elem == it.elem; }
        bool operator!=(const iterator& it) const { return elem != it.elem; }

        // переміщення ітератора
        iterator& operator++() // префіксна
        {
            if (elem != nullptr) ++elem;
            return *this;
        }
        iterator operator++(int) // постфіксна
        {
            iterator tmp(*this);
            if (elem != nullptr) ++elem;
            return tmp;
        }
        iterator& operator--() // префіксна
        {
            if (elem != nullptr) --elem;
            return *this;
        }
        iterator operator--(int) // постфіксна
        {
            iterator tmp(*this);
            if (elem != nullptr) --elem;
            return tmp;
        }

        // зсув на n позицій
        iterator& operator+=(int n) { elem += n; return *this; }
        iterator& operator-=(int n) { elem -= n; return *this; }

        // розіменування
        value_type& operator*()
        {
            if (elem != nullptr)
                return *elem;
            else
                throw NullIterator();
        }
    };
};