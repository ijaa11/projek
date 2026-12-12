#include <iostream>
#include <string>
using namespace std;

// Fungsi XOR: dipakai untuk enkripsi maupun dekripsi
string xorCipher(const string& teks, const string& kunci) {
    string hasil = teks;
    for (size_t i = 0; i < teks.size(); i++) {
        hasil[i] = teks[i] ^ kunci[i % kunci.size()]; // kunci diulang jika lebih pendek
    }
    return hasil;
}

int main() {
    string pesan, kunci;

    cout << "Masukkan pesan rahasia: ";
    getline(cin, pesan);
    cout << "Masukkan kunci: ";
    getline(cin, kunci);

    // Enkripsi
    string terenkripsi = xorCipher(pesan, kunci);
    cout << "\nPesan terenkripsi (bentuk char, mungkin tidak terbaca): ";
    cout << terenkripsi << endl;

    // Dekripsi (pakai fungsi yang sama)
    string terdekripsi = xorCipher(terenkripsi, kunci);
    cout << "Pesan setelah didekripsi: " << terdekripsi << endl;

    return 0;
}