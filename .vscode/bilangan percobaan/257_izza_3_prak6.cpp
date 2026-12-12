
#include <iostream>
#include <fstream>
using namespace std;

struct LogMisi {
    string kodeMisi;
    string namaAgen;
    string status;
};

int main() {
    LogMisi misi;
    LogMisi *p = &misi;
    cin >> p->kodeMisi >> p->namaAgen >> p->status;
    ofstream file("log_misi.txt", ios::app);
    file << p->kodeMisi << " " << p->namaAgen << " " << p->status << endl;
    file.close();
    ifstream baca("log_misi.txt");
    cout << "Riwayat Log Misi Server" << endl;
    string kode, nama, status;
    while (baca >> kode >> nama >> status) {
        cout << kode << " - " << nama << " : " << status << endl;
    }
    baca.close();
    return 0;
}
