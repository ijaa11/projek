#include <iostream>
using namespace std;
const float harga = 50000;
int main() {
    int umur;
   double harga , total;

    cout << " umur: ";
    cin >> umur;

    if (umur > 17 ) {
        int diskon = harga - (harga * 20 /100);
        cout << "harga tiket : ";
    } else {
        cout << "no diskon.";
    }
    cout << "Total harga tiket miyuki: "<<harga<<endl;
   
    return 0;
}