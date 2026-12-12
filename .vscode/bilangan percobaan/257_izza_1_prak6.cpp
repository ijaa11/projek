#include <iostream>
using namespace std;

int main() {
    int n, k;
    int *p;
    cin >> n;
    p = &n;
    cout << "Nilai awal: " << n << endl;
    cout << "Alamat memori: " << p << endl;
    cin >> k;
    *p = *p + k;
    cout << "Nilai setelah kalibrasi: " << n << endl;

    return 0;
}
    