#include <iostream>
using namespace std;

int main() {
    int golongan;
    float Ipk;

    cout << "Golongan UKT (1-4): ";
    cin >> golongan;
    cout << "Ipk: ";
    cin >> Ipk;

    switch (golongan) {

        case 1:
            if (Ipk >= 3.50) {
                cout << "Status: Bebas UKT Penuh (100%)" << endl;
            } else if (Ipk >= 3.00) {
                cout << "Status: Potongan UKT 50%" << endl;
            } else {
                cout << "Status: Tidak Dapat Bantuan" << endl;
            }
            break;

        case 2:
            if (Ipk >= 3.75) {
                cout << "Status: Potongan UKT 75%" << endl;
            } else if (Ipk >= 3.50) {
                cout << "Status: Potongan UKT 25%" << endl;
            } else {
                cout << "Status: Tidak Dapat Bantuan" << endl;
            }
            break;

     
            cout << "Golongan UKT tidak valid" << endl;

    }

    return 0;
}