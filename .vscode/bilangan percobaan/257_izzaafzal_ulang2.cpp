#include <iostream>
using namespace std;
int main(){
    int nominal;
    int target = 10000000;
    int hari = 0;
    int galangan = 0;

    cout<<"Input Nominal Harian: "<<endl;
    cin>>nominal;
    
     while ( galangan <= target) {
        hari++;
        int danaHariIni = nominal * hari;
        galangan += danaHariIni;
    }

    cout<<"Miyuki membutuhkan waktu: "<<hari<<endl;
    cout<<"Total dana terkumpul: "<<galangan<<endl;
    return 0;

}