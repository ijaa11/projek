#include <iostream>
using namespace std;

int main(){
    float UH, UTS, UAS, nilaiAkhir;

    cout << "Nilai UH = ";
    cin >> UH;

    cout << "Nilai UTS = ";
    cin >> UTS;

    cout << "Nilai UAS = ";
    cin >> UAS;

    nilaiAkhir = (UH * 0.3) + (UTS * 0.3) + (UAS * 0.4);

    cout << "Nilai Akhir = " << nilaiAkhir << endl;

    return 0;
}