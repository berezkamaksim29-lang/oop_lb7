#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;



class MyEmptyException {};  

class MyParamsException {   
public:
    double a, b;
    MyParamsException(double a, double b) : a(a), b(b) {}
};

class MyDerivedException : public runtime_error { 
    double a, b;
public:
    MyDerivedException(double a, double b)
        : runtime_error("MyDerivedException: invalid equation"), a(a), b(b) {
    }

    double getA() const { return a; }
    double getB() const { return b; }
};


void parseEquation(const string& eq, double& a, double& b)
{

    string s;
    for (char c : eq)
        if (!isspace(c)) s += c;

    size_t x_pos = s.find('x');
    size_t eq_pos = s.find('=');

    if (x_pos == string::npos || eq_pos == string::npos)
        throw invalid_argument("Невiрний формат рiвняння");


    string a_str = s.substr(0, x_pos);
    if (a_str == "" || a_str == "+") a = 1;
    else if (a_str == "-") a = -1;
    else a = stod(a_str);


    string b_str = s.substr(x_pos + 1, eq_pos - x_pos - 1);
    if (b_str == "") b = 0;
    else b = stod(b_str);


    string right = s.substr(eq_pos + 1);
    if (right != "0")
        throw invalid_argument("Права частина має бути 0");
}



double root1(double a, double b)
{
    if (a == 0) throw invalid_argument("a = 0 (root1)");
    return -b / a;
}

double root2(double a, double b) throw()
{
    if (a == 0) {
        cout << "root2: error (throw()), повертаю 0\n";
        return 0;
    }
    return -b / a;
}

double root3(double a, double b) throw(invalid_argument)
{
    if (a == 0) throw invalid_argument("a = 0 (root3)");
    return -b / a;
}

double root4_empty(double a, double b) throw(MyEmptyException)
{
    if (a == 0) throw MyEmptyException();
    return -b / a;
}

double root4_params(double a, double b) throw(MyParamsException)
{
    if (a == 0) throw MyParamsException(a, b);
    return -b / a;
}

double root4_derived(double a, double b) throw(MyDerivedException)
{
    if (a == 0) throw MyDerivedException(a, b);
    return -b / a;
}


int main()
{
    setlocale(LC_ALL, "ukr");
    string equation;
    cout << "Введiть рiвняння (формат: ax + b = 0): ";
    getline(cin, equation);

    double a, b;

    try {
        parseEquation(equation, a, b);
    }
    catch (exception& e) {
        cout << "Помилка розбору рiвняння: " << e.what() << endl;
        return 0;
    }

    cout << "\nРозiбрано: a = " << a << ", b = " << b << "\n\n";


    try {
        cout << "root1: x = " << root1(a, b) << endl;
    }
    catch (invalid_argument& e) {
        cout << "Виключення root1: " << e.what() << endl;
    }


    try {
        cout << "root2: x = " << root2(a, b) << endl;
    }
    catch (...) {
        cout << "root2: помилка" << endl;
    }


    try {
        cout << "root3: x = " << root3(a, b) << endl;
    }
    catch (invalid_argument& e) {
        cout << "Виключення root3: " << e.what() << endl;
    }

    try {
        cout << "root4_empty: x = " << root4_empty(a, b) << endl;
    }
    catch (MyEmptyException&) {
        cout << "Виключення root4_empty: MyEmptyException" << endl;
    }

    try {
        cout << "root4_params: x = " << root4_params(a, b) << endl;
    }
    catch (MyParamsException& e) {
        cout << "Виключення root4_params: a=" << e.a << ", b=" << e.b << endl;
    }

    try {
        cout << "root4_derived: x = " << root4_derived(a, b) << endl;
    }
    catch (MyDerivedException& e) {
        cout << "Виключення root4_derived: " << e.what()
            << "  (a=" << e.getA() << ", b=" << e.getB() << ")" << endl;
    }

    return 0;
}
