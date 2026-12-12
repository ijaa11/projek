#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cout << "";
    cin >> N;
    cin.ignore(); 

    string barang[N];  

    //namabarang
    for (int i = 0; i < N; i++) {
        cout << "Nama barang ke-" << i + 1 << ": ";
        getline(cin, barang[i]);
    }

    
    cout << "\nDaftar Inventaris Rapi:" << endl;
    for (int i = 0; i < N; i++) {
        cout << i + 1 << ". " << barang[i] << endl;
    }

}