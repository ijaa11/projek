#include <iostream>
#include <fstream>
#include <ctime>
#include <string>
#include <cmath>
#include <cstdint>
#include <cstring>
using namespace std;

// ==================================================
// KONFIGURASI
// ==================================================

const string PASSWORD_BENDAHARA = "classfund123";

const int MAX_ANGGOTA = 100;
const int MAX_PERIODE = 500;
const int MAX_TAGIHAN = 10000;
const int MAX_TRANSAKSI = 10000;

// ==================================================
// STRUCT
// ==================================================

struct Anggota {
    string nim;
    string nama;
    string kelas;
};

struct Periode {
    int nomor;
    string tanggal;
    long long nominal;
};

struct Tagihan {
    string nim;
    int periode;
    long long nominal;
    long long dibayar;
};

struct Transaksi {
    int id;
    string tanggal;
    string jam;
    string jenis;
    string nim;
    string keterangan;
    long long nominal;
};

// ==================================================
// ARRAY GLOBAL
// ==================================================

Anggota anggota[MAX_ANGGOTA];
Periode periode[MAX_PERIODE];
Tagihan tagihan[MAX_TAGIHAN];
Transaksi transaksi[MAX_TRANSAKSI];

int jumlahAnggota = 0;
int jumlahPeriode = 0;
int jumlahTagihan = 0;
int jumlahTransaksi = 0;

// ==================================================
// INPUT DAN KONVERSI ANGKA
// ==================================================

string inputTeks() {
    string teks;
    getline(cin, teks);
    return teks;
}

bool ubahAngka(string teks, long long &hasil) {
    if (teks.empty()) {
        return false;
    }

    int i = 0;
    bool negatif = false;

    if (teks[0] == '-') {
        negatif = true;
        i = 1;
    }

    if (i == teks.length()) {
        return false;
    }

    hasil = 0;

    for (; i < teks.length(); i++) {
        if (teks[i] < '0' || teks[i] > '9') {
            return false;
        }

        hasil = hasil * 10 + (teks[i] - '0');
    }

    if (negatif) {
        hasil = -hasil;
    }

    return true;
}

long long inputAngka() {
    string teks;
    long long angka;

    while (true) {
        teks = inputTeks();

        if (ubahAngka(teks, angka)) {
            return angka;
        }

        cout << "Input harus berupa angka: ";
    }
}

// ==================================================
// FUNGSI TABEL
// ==================================================

void garis(int panjang) {
    for (int i = 0; i < panjang; i++) {
        cout << "-";
    }
    cout << "\n";
}

void cetakKolom(string teks, int lebar) {
    if (teks.length() > lebar) {
        teks = teks.substr(0, lebar);
    }

    cout << "| " << teks;

    for (int i = teks.length(); i < lebar; i++) {
        cout << " ";
    }

    cout << " ";
}

void kolomAngka(string teks, int lebar) {
    if (teks.length() > lebar) {
        teks = teks.substr(0, lebar);
    }

    for (int i = teks.length(); i < lebar; i++) {
        cout << " ";
    }

    cout << teks << " |";
}

// ==================================================
// WAKTU OTOMATIS
// ==================================================

void ambilWaktu(string &tanggal, string &jam) {
    time_t sekarang = time(0);
    tm *waktu = localtime(&sekarang);

    char bufferTanggal[20];
    char bufferJam[20];

    strftime(bufferTanggal, sizeof(bufferTanggal),
             "%d-%m-%Y", waktu);

    strftime(bufferJam, sizeof(bufferJam),
             "%H:%M:%S", waktu);

    tanggal = bufferTanggal;
    jam = bufferJam;
}

// ==================================================
// VALIDASI TANGGAL
// ==================================================

bool validTanggal(string tanggal) {
    if (tanggal.length() != 10 ||
        tanggal[2] != '-' ||
        tanggal[5] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5) {
            if (tanggal[i] < '0' || tanggal[i] > '9') {
                return false;
            }
        }
    }

    long long hari, bulan, tahun;

    ubahAngka(tanggal.substr(0, 2), hari);
    ubahAngka(tanggal.substr(3, 2), bulan);
    ubahAngka(tanggal.substr(6, 4), tahun);

    if (tahun < 1 || bulan < 1 || bulan > 12) {
        return false;
    }

    int jumlahHari[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (tahun % 400 == 0 ||
        (tahun % 4 == 0 && tahun % 100 != 0)) {
        jumlahHari[1] = 29;
    }

    if (hari < 1 || hari > jumlahHari[bulan - 1]) {
        return false;
    }

    return true;
}

string inputTanggal() {
    string tanggal;

    while (true) {
        tanggal = inputTeks();

        if (validTanggal(tanggal)) {
            return tanggal;
        }

        cout << "Tanggal tidak valid. Gunakan DD-MM-YYYY: ";
    }
}

int tanggalKeAngka(string tanggal) {
    long long hari, bulan, tahun;

    ubahAngka(tanggal.substr(0, 2), hari);
    ubahAngka(tanggal.substr(3, 2), bulan);
    ubahAngka(tanggal.substr(6, 4), tahun);

    return tahun * 10000 + bulan * 100 + hari;
}

// ==================================================
// MEMECAH DATA FILE
// ==================================================

int pecahData(string baris, string data[], int maksimal) {
    int jumlah = 0;
    int awal = 0;

    for (int i = 0; i <= baris.length(); i++) {
        if (i == baris.length() || baris[i] == '|') {
            if (jumlah >= maksimal) {
                return jumlah;
            }

            data[jumlah] = baris.substr(awal, i - awal);
            jumlah++;
            awal = i + 1;
        }
    }

    return jumlah;
}

// ==================================================
// PENYIMPANAN DATA
// ==================================================

void simpanData() {
    ofstream file;

    file.open("anggota.txt");

    for (int i = 0; i < jumlahAnggota; i++) {
        file << anggota[i].nim << "|"
             << anggota[i].nama << "|"
             << anggota[i].kelas << "\n";
    }

    file.close();

    file.open("periode.txt");

    for (int i = 0; i < jumlahPeriode; i++) {
        file << periode[i].nomor << "|"
             << periode[i].tanggal << "|"
             << periode[i].nominal << "\n";
    }

    file.close();

    file.open("tagihan.txt");

    for (int i = 0; i < jumlahTagihan; i++) {
        file << tagihan[i].nim << "|"
             << tagihan[i].periode << "|"
             << tagihan[i].nominal << "|"
             << tagihan[i].dibayar << "\n";
    }

    file.close();

    file.open("transaksi.txt");

    for (int i = 0; i < jumlahTransaksi; i++) {
        file << transaksi[i].id << "|"
             << transaksi[i].tanggal << "|"
             << transaksi[i].jam << "|"
             << transaksi[i].jenis << "|"
             << transaksi[i].nim << "|"
             << transaksi[i].keterangan << "|"
             << transaksi[i].nominal << "\n";
    }

    file.close();
}

// ==================================================
// MEMUAT DATA
// ==================================================

void muatData() {
    ifstream file;
    string baris;
    string data[7];
    long long angka;

    file.open("anggota.txt");

    while (getline(file, baris)) {
        if (jumlahAnggota >= MAX_ANGGOTA) {
            break;
        }

        if (pecahData(baris, data, 7) == 3) {
            anggota[jumlahAnggota].nim = data[0];
            anggota[jumlahAnggota].nama = data[1];
            anggota[jumlahAnggota].kelas = data[2];

            jumlahAnggota++;
        }
    }

    file.close();

    file.open("periode.txt");

    while (getline(file, baris)) {
        if (jumlahPeriode >= MAX_PERIODE) {
            break;
        }

        if (pecahData(baris, data, 7) == 3) {
            ubahAngka(data[0], angka);
            periode[jumlahPeriode].nomor = angka;

            periode[jumlahPeriode].tanggal = data[1];

            ubahAngka(data[2], angka);
            periode[jumlahPeriode].nominal = angka;

            jumlahPeriode++;
        }
    }

    file.close();

    file.open("tagihan.txt");

    while (getline(file, baris)) {
        if (jumlahTagihan >= MAX_TAGIHAN) {
            break;
        }

        if (pecahData(baris, data, 7) == 4) {
            tagihan[jumlahTagihan].nim = data[0];

            ubahAngka(data[1], angka);
            tagihan[jumlahTagihan].periode = angka;

            ubahAngka(data[2], angka);
            tagihan[jumlahTagihan].nominal = angka;

            ubahAngka(data[3], angka);
            tagihan[jumlahTagihan].dibayar = angka;

            jumlahTagihan++;
        }
    }

    file.close();

    file.open("transaksi.txt");

    while (getline(file, baris)) {
        if (jumlahTransaksi >= MAX_TRANSAKSI) {
            break;
        }

        if (pecahData(baris, data, 7) == 7) {
            ubahAngka(data[0], angka);
            transaksi[jumlahTransaksi].id = angka;

            transaksi[jumlahTransaksi].tanggal = data[1];
            transaksi[jumlahTransaksi].jam = data[2];
            transaksi[jumlahTransaksi].jenis = data[3];
            transaksi[jumlahTransaksi].nim = data[4];
            transaksi[jumlahTransaksi].keterangan = data[5];

            ubahAngka(data[6], angka);
            transaksi[jumlahTransaksi].nominal = angka;

            jumlahTransaksi++;
        }
    }

    file.close();
}

// ==================================================
// PENCARIAN ANGGOTA
// ==================================================

int cariAnggota(string nim) {
    for (int i = 0; i < jumlahAnggota; i++) {
        if (anggota[i].nim == nim) {
            return i;
        }
    }

    return -1;
}

// ==================================================
// PERHITUNGAN TAGIHAN
// ==================================================

long long hitungTagihanAnggota(string nim) {
    long long total = 0;

    for (int i = 0; i < jumlahTagihan; i++) {
        if (tagihan[i].nim == nim) {
            total += tagihan[i].nominal;
        }
    }

    return total;
}

long long hitungPembayaranAnggota(string nim) {
    long long total = 0;

    for (int i = 0; i < jumlahTagihan; i++) {
        if (tagihan[i].nim == nim) {
            total += tagihan[i].dibayar;
        }
    }

    return total;
}

long long hitungTunggakanAnggota(string nim) {
    return hitungTagihanAnggota(nim) -
           hitungPembayaranAnggota(nim);
}

// Rekursi untuk menghitung seluruh tunggakan

long long totalTunggakanRekursif(int index) {
    if (index >= jumlahAnggota) {
        return 0;
    }

    return hitungTunggakanAnggota(anggota[index].nim) +
           totalTunggakanRekursif(index + 1);
}

// ==================================================
// PERHITUNGAN SALDO
// ==================================================

long long hitungSaldoSampaiTanggal(int batasTanggal) {
    long long saldo = 0;

    for (int i = 0; i < jumlahTransaksi; i++) {
        int tanggal = tanggalKeAngka(transaksi[i].tanggal);

        if (tanggal < batasTanggal) {
            if (transaksi[i].jenis == "PEMASUKAN") {
                saldo += transaksi[i].nominal;
            }
            else if (transaksi[i].jenis == "PENGELUARAN") {
                saldo -= transaksi[i].nominal;
            }
        }
    }

    return saldo;
}

// ==================================================
// MENAMBAH TRANSAKSI
// ==================================================

bool tambahTransaksi(
    string jenis,
    string nim,
    string keterangan,
    long long nominal
) {
    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        cout << "Kapasitas transaksi penuh!\n";
        return false;
    }

    Transaksi &t = transaksi[jumlahTransaksi];

    t.id = jumlahTransaksi + 1;
    ambilWaktu(t.tanggal, t.jam);

    t.jenis = jenis;
    t.nim = nim;
    t.keterangan = keterangan;
    t.nominal = nominal;

    jumlahTransaksi++;

    return true;
}

// ==================================================
// LOGIN BENDAHARA
// ==================================================

bool loginBendahara() {
    string password;

    cout << "\n====================================\n";
    cout << "          LOGIN BENDAHARA\n";
    cout << "====================================\n";

    for (int i = 1; i <= 3; i++) {
        cout << "Masukkan password: ";
        password = inputTeks();

        if (password == PASSWORD_BENDAHARA) {
            cout << "\nLogin berhasil!\n";
            return true;
        }

        cout << "Password salah!\n";
        cout << "Sisa percobaan: " << 3 - i << "\n";
    }

    cout << "\nAkses bendahara ditolak!\n";

    return false;
}

// ==================================================
// ANGGOTA: INFORMASI
// ==================================================

void tampilkanInformasiAnggota(int index) {
    string nim = anggota[index].nim;

    cout << "\n====================================\n";
    cout << "          INFORMASI ANGGOTA\n";
    cout << "====================================\n";

    cout << "NIM       : " << anggota[index].nim << "\n";
    cout << "Nama      : " << anggota[index].nama << "\n";
    cout << "Kelas     : " << anggota[index].kelas << "\n";

    cout << "------------------------------------\n";

    cout << "Total Tagihan : Rp"
         << hitungTagihanAnggota(nim) << "\n";

    cout << "Total Dibayar : Rp"
         << hitungPembayaranAnggota(nim) << "\n";

    cout << "Tunggakan     : Rp"
         << hitungTunggakanAnggota(nim) << "\n";
}

// ==================================================
// ANGGOTA: RIWAYAT PEMBAYARAN
// ==================================================

void riwayatPembayaran(string nim) {
    cout << "\n============================================================\n";
    cout << "                  RIWAYAT PEMBAYARAN\n";
    cout << "============================================================\n";

    cout << "| No  | Tanggal     | Jam        | Nominal       |\n";

    garis(61);

    int nomor = 0;

    for (int i = 0; i < jumlahTransaksi; i++) {
        if (transaksi[i].jenis == "PEMASUKAN" &&
            transaksi[i].nim == nim) {

            nomor++;

            cout << "| ";
            kolomAngka(to_string(nomor), 3);
            cout << " ";

            cetakKolom(transaksi[i].tanggal, 11);
            cout << " ";

            cetakKolom(transaksi[i].jam, 10);
            cout << " ";

            kolomAngka("Rp" + to_string(transaksi[i].nominal), 13);
            cout << "\n";
        }
    }

    if (nomor == 0) {
        cout << "| Belum ada riwayat pembayaran.                       |\n";
    }

    garis(61);
}

// ==================================================
// ANGGOTA: ALOKASI PEMBAYARAN
// ==================================================

void alokasikanPembayaran(
    Tagihan *data,
    string nim,
    long long &sisa
) {
    for (int i = 0; i < jumlahTagihan && sisa > 0; i++) {
        if (data[i].nim == nim) {
            long long belumDibayar =
                data[i].nominal - data[i].dibayar;

            if (belumDibayar > 0) {
                long long bayar;

                if (sisa >= belumDibayar) {
                    bayar = belumDibayar;
                }
                else {
                    bayar = sisa;
                }

                data[i].dibayar += bayar;
                sisa -= bayar;
            }
        }
    }
}

// ==================================================
// ANGGOTA: BAYAR KAS
// ==================================================

void bayarKas(int index) {
    string nim = anggota[index].nim;

    long long tunggakan = hitungTunggakanAnggota(nim);

    cout << "\n====================================\n";
    cout << "             BAYAR KAS\n";
    cout << "====================================\n";

    cout << "Total Tunggakan: Rp" << tunggakan << "\n";

    if (tunggakan <= 0) {
        cout << "Tidak ada tunggakan!\n";
        return;
    }

    cout << "Masukkan nominal pembayaran: Rp";
    long long nominal = inputAngka();

    if (nominal <= 0 || nominal > tunggakan) {
        cout << "Nominal pembayaran tidak valid!\n";
        return;
    }

    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        cout << "Kapasitas transaksi penuh!\n";
        return;
    }

    long long sisa = nominal;

    alokasikanPembayaran(tagihan, nim, sisa);

    if (!tambahTransaksi(
        "PEMASUKAN",
        nim,
        "Pembayaran kas",
        nominal
    )) {
        return;
    }

    simpanData();

    Transaksi &t = transaksi[jumlahTransaksi - 1];

    cout << "\nPembayaran berhasil!\n";
    cout << "Nominal : Rp" << nominal << "\n";
    cout << "Waktu   : " << t.tanggal << " " << t.jam << "\n";

    cout << "Sisa Tunggakan: Rp"
         << hitungTunggakanAnggota(nim) << "\n";
}

// ==================================================
// MENU ANGGOTA
// ==================================================

void menuAnggota() {
    string nim;

    cout << "\nMasukkan NIM: ";
    nim = inputTeks();

    int index = cariAnggota(nim);

    if (index == -1) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    int pilih;

    do {
        tampilkanInformasiAnggota(index);

        cout << "\n====================================\n";
        cout << "             MENU ANGGOTA\n";
        cout << "====================================\n";
        cout << "1. Bayar Kas\n";
        cout << "2. Riwayat Pembayaran\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";

        pilih = inputAngka();

        switch (pilih) {
            case 1:
                bayarKas(index);
                break;

            case 2:
                riwayatPembayaran(nim);
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilih != 0);
}

// ==================================================
// BENDAHARA: TAMBAH ANGGOTA
// ==================================================

void tambahAnggota() {
    if (jumlahAnggota >= MAX_ANGGOTA) {
        cout << "Kapasitas anggota penuh!\n";
        return;
    }

    Anggota baru;

    cout << "\n====================================\n";
    cout << "            TAMBAH ANGGOTA\n";
    cout << "====================================\n";

    cout << "Masukkan NIM   : ";
    baru.nim = inputTeks();

    if (baru.nim.empty() ||
        baru.nim.find('|') != string::npos) {
        cout << "NIM tidak valid!\n";
        return;
    }

    if (cariAnggota(baru.nim) != -1) {
        cout << "NIM sudah terdaftar!\n";
        return;
    }

    cout << "Masukkan Nama  : ";
    baru.nama = inputTeks();

    cout << "Masukkan Kelas : ";
    baru.kelas = inputTeks();

    if (baru.nama.empty() || baru.kelas.empty() ||
        baru.nama.find('|') != string::npos ||
        baru.kelas.find('|') != string::npos) {
        cout << "Data tidak valid!\n";
        return;
    }

    anggota[jumlahAnggota] = baru;
    jumlahAnggota++;

    simpanData();

    cout << "\nAnggota berhasil ditambahkan!\n";
}

// ==================================================
// BENDAHARA: BUAT PERIODE KAS
// ==================================================

void buatPeriodeBaru() {
    if (jumlahPeriode >= MAX_PERIODE ||
        jumlahTagihan + jumlahAnggota > MAX_TAGIHAN) {
        cout << "Kapasitas data penuh!\n";
        return;
    }

    if (jumlahAnggota == 0) {
        cout << "Belum ada anggota terdaftar!\n";
        return;
    }

    cout << "\n====================================\n";
    cout << "         BUAT PERIODE KAS BARU\n";
    cout << "====================================\n";

    cout << "Tanggal Periode (DD-MM-YYYY): ";
    string tanggal = inputTanggal();

    cout << "Nominal Kas: Rp";
    long long nominal = inputAngka();

    if (nominal <= 0) {
        cout << "Nominal harus lebih dari 0!\n";
        return;
    }

    int nomor = jumlahPeriode + 1;

    periode[jumlahPeriode].nomor = nomor;
    periode[jumlahPeriode].tanggal = tanggal;
    periode[jumlahPeriode].nominal = nominal;

    jumlahPeriode++;

    for (int i = 0; i < jumlahAnggota; i++) {
        tagihan[jumlahTagihan].nim = anggota[i].nim;
        tagihan[jumlahTagihan].periode = nomor;
        tagihan[jumlahTagihan].nominal = nominal;
        tagihan[jumlahTagihan].dibayar = 0;

        jumlahTagihan++;
    }

    simpanData();

    cout << "\nPeriode kas berhasil dibuat!\n";
    cout << "Nomor Periode : " << nomor << "\n";
    cout << "Tanggal       : " << tanggal << "\n";
    cout << "Nominal       : Rp" << nominal << "\n";
    cout << "Jumlah Anggota: " << jumlahAnggota << "\n";
    cout << "Tagihan berhasil dibuat!\n";
}

// ==================================================
// BENDAHARA: REKAP KAS ANGGOTA
// ==================================================

void rekapTunggakan() {
    cout << "\n==========================================================================\n";
    cout << "                         REKAP KAS ANGGOTA\n";
    cout << "==========================================================================\n";

    cout << "| No  | NIM          | Nama            | Tagihan   | Dibayar   | Tunggakan |\n";

    garis(78);

    long long totalTagihan = 0;
    long long totalDibayar = 0;

    for (int i = 0; i < jumlahAnggota; i++) {
        string nim = anggota[i].nim;

        long long t = hitungTagihanAnggota(nim);
        long long d = hitungPembayaranAnggota(nim);
        long long s = t - d;

        totalTagihan += t;
        totalDibayar += d;

        cout << "| ";
        kolomAngka(to_string(i + 1), 3);
        cout << " ";

        cetakKolom(nim, 12);
        cout << " ";

        cetakKolom(anggota[i].nama, 15);
        cout << " ";

        kolomAngka("Rp" + to_string(t), 9);
        cout << " ";

        kolomAngka("Rp" + to_string(d), 9);
        cout << " ";

        kolomAngka("Rp" + to_string(s), 9);
        cout << "\n";
    }

    garis(78);

    cout << "Jumlah Anggota  : " << jumlahAnggota << "\n";
    cout << "Total Tagihan   : Rp" << totalTagihan << "\n";
    cout << "Total Dibayar   : Rp" << totalDibayar << "\n";
    cout << "Total Tunggakan : Rp"
         << totalTunggakanRekursif(0) << "\n";
}

// ==================================================
// BENDAHARA: CATAT PENGELUARAN
// ==================================================

void catatPengeluaran() {
    cout << "\n====================================\n";
    cout << "          CATAT PENGELUARAN\n";
    cout << "====================================\n";

    cout << "Keperluan: ";
    string keterangan = inputTeks();

    if (keterangan.empty() ||
        keterangan.find('|') != string::npos) {
        cout << "Keperluan tidak valid!\n";
        return;
    }

    cout << "Nominal: Rp";
    long long nominal = inputAngka();

    if (nominal <= 0) {
        cout << "Nominal harus lebih dari 0!\n";
        return;
    }

    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        cout << "Kapasitas transaksi penuh!\n";
        return;
    }

    tambahTransaksi(
        "PENGELUARAN",
        "-",
        keterangan,
        nominal
    );

    simpanData();

    Transaksi &t = transaksi[jumlahTransaksi - 1];

    cout << "\nPengeluaran berhasil dicatat!\n";
    cout << "Tanggal : " << t.tanggal << "\n";
    cout << "Jam     : " << t.jam << "\n";
    cout << "Nominal : Rp" << t.nominal << "\n";
}

// ==================================================
// BENDAHARA: LAPORAN KEUANGAN BULANAN
// ==================================================

void laporanBulanan() {
    cout << "\n====================================\n";
    cout << "       LAPORAN KEUANGAN BULANAN\n";
    cout << "====================================\n";

    cout << "Masukkan Bulan (1-12): ";
    long long bulan = inputAngka();

    cout << "Masukkan Tahun: ";
    long long tahun = inputAngka();

    if (bulan < 1 || bulan > 12 ||
        tahun < 1 || tahun > 9999) {
        cout << "Bulan atau tahun tidak valid!\n";
        return;
    }

    string namaBulan[] = {
        "", "Januari", "Februari", "Maret",
        "April", "Mei", "Juni",
        "Juli", "Agustus", "September",
        "Oktober", "November", "Desember"
    };

    int awalBulan = tahun * 10000 + bulan * 100 + 1;

    int bulanBerikutnya;
    int tahunBerikutnya = tahun;

    if (bulan == 12) {
        bulanBerikutnya = 1;
        tahunBerikutnya++;
    }
    else {
        bulanBerikutnya = bulan + 1;
    }

    int awalBulanBerikutnya =
        tahunBerikutnya * 10000 +
        bulanBerikutnya * 100 + 1;

    long long saldoAwal = hitungSaldoSampaiTanggal(awalBulan);

    long long pemasukan = 0;
    long long pengeluaran = 0;

    cout << "\n============================================================\n";
    cout << "              LAPORAN " << namaBulan[bulan]
         << " " << tahun << "\n";
    cout << "============================================================\n";

    // RINCIAN PEMASUKAN

    cout << "\nRINCIAN PEMASUKAN\n";

    cout << "| Tanggal     | Jam        | Anggota          | Nominal      |\n";

    garis(62);

    int jumlahPemasukan = 0;

    for (int i = 0; i < jumlahTransaksi; i++) {
        int tgl = tanggalKeAngka(transaksi[i].tanggal);

        if (tgl >= awalBulan &&
            tgl < awalBulanBerikutnya &&
            transaksi[i].jenis == "PEMASUKAN") {

            jumlahPemasukan++;
            pemasukan += transaksi[i].nominal;

            int index = cariAnggota(transaksi[i].nim);

            string nama;

            if (index == -1) {
                nama = transaksi[i].nim;
            }
            else {
                nama = anggota[index].nama;
            }

            cout << "| ";

            cetakKolom(transaksi[i].tanggal, 11);
            cout << " ";

            cetakKolom(transaksi[i].jam, 10);
            cout << " ";

            cetakKolom(nama, 16);
            cout << " ";

            kolomAngka("Rp" + to_string(transaksi[i].nominal), 12);
            cout << "\n";
        }
    }

    if (jumlahPemasukan == 0) {
        cout << "| Belum ada pemasukan pada bulan ini.               |\n";
    }

    garis(62);

    cout << "Total Pemasukan: Rp" << pemasukan << "\n";

    // RINCIAN PENGELUARAN

    cout << "\nRINCIAN PENGELUARAN\n";

    cout << "| Tanggal     | Jam        | Keperluan              | Nominal      |\n";

    garis(68);

    int jumlahPengeluaran = 0;

    for (int i = 0; i < jumlahTransaksi; i++) {
        int tgl = tanggalKeAngka(transaksi[i].tanggal);

        if (tgl >= awalBulan &&
            tgl < awalBulanBerikutnya &&
            transaksi[i].jenis == "PENGELUARAN") {

            jumlahPengeluaran++;
            pengeluaran += transaksi[i].nominal;

            cout << "| ";

            cetakKolom(transaksi[i].tanggal, 11);
            cout << " ";

            cetakKolom(transaksi[i].jam, 10);
            cout << " ";

            cetakKolom(transaksi[i].keterangan, 22);
            cout << " ";

            kolomAngka("Rp" + to_string(transaksi[i].nominal), 12);
            cout << "\n";
        }
    }

    if (jumlahPengeluaran == 0) {
        cout << "| Belum ada pengeluaran pada bulan ini.             |\n";
    }

    garis(68);

    cout << "Total Pengeluaran: Rp" << pengeluaran << "\n";

    // RINGKASAN KEUANGAN

    long long arusKasBersih = pemasukan - pengeluaran;
    long long saldoAkhir = saldoAwal + arusKasBersih;

    cout << "\n============================================================\n";
    cout << "                  RINGKASAN KEUANGAN\n";
    cout << "============================================================\n";

    cout << "Saldo Awal        : Rp" << saldoAwal << "\n";
    cout << "Total Pemasukan   : Rp" << pemasukan << "\n";
    cout << "Total Pengeluaran : Rp" << pengeluaran << "\n";
    cout << "Arus Kas Bersih   : Rp" << arusKasBersih << "\n";
    cout << "Saldo Akhir       : Rp" << saldoAkhir << "\n";

    cout << "============================================================\n";
}

// ==================================================
// MENU BENDAHARA
// ==================================================

void menuBendahara() {
    int pilih;

    do {
        cout << "\n====================================\n";
        cout << "           MENU BENDAHARA\n";
        cout << "====================================\n";
        cout << "1. Tambah Anggota\n";
        cout << "2. Buat Periode Kas Baru\n";
        cout << "3. Rekap Kas Anggota\n";
        cout << "4. Catat Pengeluaran\n";
        cout << "5. Laporan Keuangan Bulanan\n";
        cout << "0. Kembali\n";
        cout << "====================================\n";
        cout << "Pilihan: ";

        pilih = inputAngka();

        switch (pilih) {
            case 1:
                tambahAnggota();
                break;

            case 2:
                buatPeriodeBaru();
                break;

            case 3:
                rekapTunggakan();
                break;

            case 4:
                catatPengeluaran();
                break;

            case 5:
                laporanBulanan();
                break;

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilih != 0);
}

// ==================================================
// PROGRAM UTAMA
// ==================================================

int main() {
    muatData();

    int pilih;

    do {
        cout << "\n====================================\n";
        cout << "          SISTEM CLASSFUND\n";
        cout << "====================================\n";
        cout << "1. Anggota\n";
        cout << "2. Bendahara\n";
        cout << "0. Keluar\n";
        cout << "====================================\n";
        cout << "Pilihan: ";

        pilih = inputAngka();

        switch (pilih) {
            case 1:
                menuAnggota();
                break;

            case 2:
                if (loginBendahara()) {
                    menuBendahara();
                }
                break;

            case 0:
                simpanData();
                cout << "\nTerima kasih telah menggunakan ClassFund!\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilih != 0);

    return 0;
}