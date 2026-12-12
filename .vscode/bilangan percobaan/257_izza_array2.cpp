#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main() {
    int N;
    cin >> N;

    string nama[N];
    double harga[N];
    double total = 0;

    for (int i = 0; i < N; i++) {
        cin >> nama[i] >> harga[i];
        total += harga[i];
    }

    double rataRata = total / N;

    cout << fixed << setprecision(0);
    cout << "Total Pengeluaran: Rp " << total << endl;
    cout << "Rata-rata Harga: Rp " << rataRata << endl;
    cout << "Komponen di atas rata-rata:" << endl;

    for (int i = 0; i < N; i++) {
        if (harga[i] > rataRata) {
            cout << nama[i] << endl;
        }
    }

    return 0;
}