#include <iostream>
using namespace std;

double Fahrenheit(double c);
double Reamur(double c);
double Kelvin(double c);

int main() {
    double c;
    cout << "masukin suhu bos: ";
    cin >> c;

    cout << "Fahrenheit:"<< Fahrenheit(c) << endl;
    cout << "Reamur: "<<Reamur(c) << endl;
    cout << "Kelvin: "<< Kelvin(c)<< endl;
    return 0;
}
double Fahrenheit(double c) {
    return (c * 9.0 / 5.0) + 32;
}
double Reamur(double c) {
    return c * 4.0 / 5.0;
} 
double Kelvin(double c) {
    return c + 273.15;
}