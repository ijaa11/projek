#include <iostream>
using namespace std;

int callRekursif = 0;
int langkahIteratif = 0;
int fibRekursif(int n);
int fibIteratif(int n);

int main() {
    int n;
    cin >> n;
    int hasil = fibRekursif(n);
    fibIteratif(n);
    cout << "Fibonacci ke-"<<n<<":"<< hasil<<endl;
    cout << "Jumlah panggilan Rekursif: "<<callRekursif<<endl;
    cout << "Jumlah Iteratif: " <<langkahIteratif<<endl;
    return 0;
}
int fibRekursif(int n){
    callRekursif++;
    if (n<= 0) return 0;
    if (n== 1) return 1;
    return fibRekursif(n - 1)+fibRekursif(n-2);
}
int fibIteratif(int n) {
    if (n <= 0) return 0;
    int a =0,b=1;
    for (int i= 2;i<= n; i++) {
        int c = a+b;
        a =b;
        b =c;
        langkahIteratif++;
    }
return b;
}