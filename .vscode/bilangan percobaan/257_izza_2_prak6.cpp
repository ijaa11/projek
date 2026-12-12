#include <iostream>
#include <iomanip>
using namespace std;

struct Anggota {
    string nama;
    int nim;
    float skor;
    char divisi;
};

int main() {
    int N;
    cin >> N;

    Anggota anggota[100];

    for (int i = 0; i < N; i++) {
        cin >> anggota[i].nama >> anggota[i].nim
            >> anggota[i].skor >> anggota[i].divisi;
    }

    int max = 0;

    for (int i = 1; i < N; i++) {
        if (anggota[i].skor > anggota[max].skor) {
            max = i;
        }
    }

    cout << fixed << setprecision(1);
    cout << "Anggota Terbaik" << endl;
    cout << "Nama: " << anggota[max].nama << endl;
    cout << "NIM: " << anggota[max].nim << endl;
    cout << "Divisi: " << anggota[max].divisi << endl;
    cout << "Skor Evaluasi: " << anggota[max].skor << endl;

    return 0;
}
