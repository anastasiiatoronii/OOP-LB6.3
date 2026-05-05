//LB6.3.cpp
#include "Vector.h"
#include <iostream>
#include <stdexcept>
#include <exception>

using namespace std;

void printVector(const Vector& v, const string& name)
{
    cout << name << " = [ ";
    for (Vector::iterator it = v.begin(); it != v.end(); ++it)
    {
        cout << *it << " ";
    }
    cout << "]" << endl;
}

int main()
{
    try
    {
        int n;
        cout << "Enter vector dimension (n): ";
        cin >> n;

        if (n <= 0) throw invalid_argument("Dimension must be > 0");

        Vector v1(n);
        Vector v2(n);

        double start_val1 = 1.0;
        for (Vector::iterator it = v1.begin(); it != v1.end(); ++it)
        {
            *it = start_val1;
            start_val1 += 1.5; 
        }

        double start_val2 = 5.0;
        for (Vector::iterator it = v2.begin(); it != v2.end(); ++it)
        {
            *it = start_val2;
            start_val2 -= 1.0;
        }

        printVector(v1, "v1");
        printVector(v2, "v2");

        cout << "\n--- Math Operations ---" << endl;
        Vector v3 = v1 + v2;
        printVector(v3, "v1 + v2");

        Vector v4 = v1 - v2;
        printVector(v4, "v1 - v2");

        cout << "Dot product (v1 * v2) = " << (v1 * v2) << endl;

        double scalar = 2.0;
        printVector(v1 * scalar, "v1 * 2.0");
        printVector(v2 / scalar, "v2 / 2.0");

        cout << "\n--- Norms ---" << endl;
        cout << "Norm(v1) = " << v1.Norm() << endl;
        cout << "Norm(v2) = " << v2.Norm() << endl;

        if (v1 > v2)
            cout << "Norm(v1) is greater than Norm(v2)" << endl;
        else if (v1 < v2)
            cout << "Norm(v1) is less than Norm(v2)" << endl;
        else
            cout << "Norms are equal" << endl;
    }
    catch (const NullIterator&)
    {
        cerr << "Error: Null Iterator exception!" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    cin.get();
    cin.get();
    return 0;
}