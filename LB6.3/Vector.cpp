//Vector.cpp
#include "Vector.h"

Vector::Vector() : data(nullptr), count(0) {}

// вектор ≥з n елемент≥в
Vector::Vector(size_type n) : count(n)
{
    data = new value_type[count];
    for (size_type i = 0; i < count; ++i)
        data[i] = 0.0;
}

// вектор ≥з n елемент≥в та заповнюЇмо значенн€м
Vector::Vector(const value_type& val, size_type n) : count(n)
{
    data = new value_type[count];
    for (size_type i = 0; i < count; ++i)
        data[i] = val;
}

// конструктор коп≥юванн€
Vector::Vector(const Vector& r) : count(r.count)
{
    data = new value_type[count];
    for (size_type i = 0; i < count; ++i)
        data[i] = r.data[i];
}

// деструктор
Vector::~Vector()
{
    delete[] data;
}

// оператор присвоЇнн€
Vector& Vector::operator=(const Vector& r)
{
    if (this != &r)
    {
        delete[] data;
        count = r.count;
        if (count > 0)
        {
            data = new value_type[count];
            for (size_type i = 0; i < count; ++i)
                data[i] = r.data[i];
        }
        else
        {
            data = nullptr;
        }
    }
    return *this;
}

// ≥тератори
Vector::iterator Vector::begin() const
{
    return iterator(data);
}

Vector::iterator Vector::end() const
{
    return iterator(data + count);
}

// ≥ндексуванн€
Vector::value_type& Vector::operator[](size_type index)
{
    if (index >= count) throw std::out_of_range("Index out of range!");
    return data[index];
}

const Vector::value_type& Vector::operator[](size_type index) const
{
    if (index >= count) throw std::out_of_range("Index out of range!");
    return data[index];
}

// додаванн€ вектор≥в
Vector Vector::operator+(const Vector& other) const
{
    if (count != other.count) throw std::invalid_argument("Different dimensions!");
    Vector res(count);
    for (size_type i = 0; i < count; ++i)
        res.data[i] = data[i] + other.data[i];
    return res;
}

// в≥дн≥манн€ вектор≥в
Vector Vector::operator-(const Vector& other) const
{
    if (count != other.count) throw std::invalid_argument("Different dimensions!");
    Vector res(count);
    for (size_type i = 0; i < count; ++i)
        res.data[i] = data[i] - other.data[i];
    return res;
}

// скал€рний добуток
Vector::value_type Vector::operator*(const Vector& other) const
{
    if (count != other.count) throw std::invalid_argument("Different dimensions!");
    value_type sum = 0;
    for (size_type i = 0; i < count; ++i)
        sum += data[i] * other.data[i];
    return sum;
}

// множенн€ на скал€р
Vector Vector::operator*(value_type scalar) const
{
    Vector res(count);
    for (size_type i = 0; i < count; ++i)
        res.data[i] = data[i] * scalar;
    return res;
}

// д≥ленн€ на скал€р
Vector Vector::operator/(value_type scalar) const
{
    if (scalar == 0) throw std::invalid_argument("Division by zero!");
    Vector res(count);
    for (size_type i = 0; i < count; ++i)
        res.data[i] = data[i] / scalar;
    return res;
}

// евкл≥дова норма
double Vector::Norm() const
{
    double sum = 0;
    for (size_type i = 0; i < count; ++i)
        sum += data[i] * data[i];
    return std::sqrt(sum);
}

// пор≥вн€нн€ норм
bool Vector::operator==(const Vector& other) const { return this->Norm() == other.Norm(); }
bool Vector::operator!=(const Vector& other) const { return this->Norm() != other.Norm(); }
bool Vector::operator>(const Vector& other) const { return this->Norm() > other.Norm(); }
bool Vector::operator<(const Vector& other) const { return this->Norm() < other.Norm(); }