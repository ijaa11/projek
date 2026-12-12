#include <bits/stdc++.h>
using namespace std;

const float PI = 3.14159;

int main()
{
float radius, keliling;

cout<< "program menghitung keliling" << endl;
cout <<"--"<< endl;

cout <<"masukan jari- jari";
cin >> radius;

keliling = 2 * PI * radius;

cout << "keliling lingkaran adalah:" << keliling << endl;

return 0;
}