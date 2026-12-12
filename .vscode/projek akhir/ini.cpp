// ============================================================
//  DUNGEON ESCAPE - Game RPG Teks (Terminal)
//  Library: iostream, string, ctime, fstream, cstdint
//  Tanpa cstdlib -> angka acak dibuat sendiri (LCG)
// ============================================================
#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
#include <cstdint>

using namespace std;

const int TOTAL_LANTAI = 5;
const int JUMLAH_ITEM = 2;
const string NAMA_ITEM[JUMLAH_ITEM] = {"Potion", "Bom"};
const string FILE_SAVE = "save.txt";

// ---------------------- STRUCT ----------------------------
struct Player {
    string nama;
    int hp, maxHp;
    int dmgMin, dmgMax;
    int level, exp, expNext;
    int item[JUMLAH_ITEM];   // [0] = potion, [1] = bom
    int lantai;              // progress lantai terakhir
};

struct Monster {
    string nama;
    int hp, maxHp;
    int dmgMin, dmgMax;
    int expReward;
};

// Data monster tiap lantai (array). Lantai 5 = boss
const Monster DAFTAR_MONSTER[TOTAL_LANTAI] = {
    {"Slime",          30,  30,  4,  8,  20},
    {"Goblin",         45,  45,  6, 11,  30},
    {"Skeleton",       60,  60,  8, 14,  45},
    {"Orc",            80,  80, 10, 16,  60},
    {"Naga Penjaga",  130, 130, 14, 22,   0}
};

// ---------------- RANDOM BUATAN SENDIRI -------------------
uint32_t seedAcak = 1;

void initAcak() {
    seedAcak = (uint32_t)time(0);
}

// Linear Congruential Generator sederhana
int acak(int minimal, int maksimal) {
    seedAcak = seedAcak * 1103515245u + 12345u;
    int hasil = (int)((seedAcak >> 16) & 0x7FFF);
    return minimal + hasil % (maksimal - minimal + 1);
}

// ---------------------- INPUT -----------------------------
int inputAngka() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus angka. Coba lagi: ";
    }
    cin.ignore(10000, '\n');
    return x;
}

// ---------------------- TAMPILAN --------------------------
void garis() {
    cout << "------------------------------------------\n";
}

void tampilStatus(const Player* p) {
    garis();
    cout << p->nama << " | Lv." << p->level
         << " | HP: " << p->hp << "/" << p->maxHp
         << " | EXP: " << p->exp << "/" << p->expNext << "\n";
    cout << "Damage: " << p->dmgMin << "-" << p->dmgMax;
    for (int i = 0; i < JUMLAH_ITEM; i++) {
        cout << " | " << NAMA_ITEM[i] << ": " << p->item[i];
    }
    cout << "\n";
    garis();
}

// ---------------------- PLAYER ----------------------------
Player buatPlayer(string nama) {
    Player p;
    p.nama = nama;
    p.maxHp = 100;
    p.hp = 100;
    p.dmgMin = 10;
    p.dmgMax = 18;
    p.level = 1;
    p.exp = 0;
    p.expNext = 30;
    p.item[0] = 3;   // potion
    p.item[1] = 1;   // bom
    p.lantai = 1;
    return p;
}

void cekLevelUp(Player* p) {
    while (p->exp >= p->expNext) {
        p->exp -= p->expNext;
        p->level++;
        p->expNext += 30;
        p->maxHp += 20;
        p->hp = p->maxHp;       // HP penuh saat naik level
        p->dmgMin += 3;
        p->dmgMax += 3;
        cout << "\n*** LEVEL UP! Sekarang level " << p->level
             << ". HP pulih penuh, damage naik! ***\n";
    }
}

// ---------------------- AKSI BATTLE -----------------------
void serang(Player* p, Monster* m) {
    int dmg = acak(p->dmgMin, p->dmgMax);
    if (acak(1, 100) <= 20) {          // 20% critical
        dmg *= 2;
        cout << "CRITICAL! ";
    }
    m->hp -= dmg;
    if (m->hp < 0) m->hp = 0;
    cout << p->nama << " menyerang " << m->nama
         << " dan memberi " << dmg << " damage.\n";
}

void monsterSerang(Monster* m, Player* p) {
    int dmg = acak(m->dmgMin, m->dmgMax);
    p->hp -= dmg;
    if (p->hp < 0) p->hp = 0;
    cout << m->nama << " membalas! Kamu kena " << dmg << " damage.\n";
}

bool pakaiPotion(Player* p) {
    if (p->item[0] <= 0) {
        cout << "Potion habis!\n";
        return false;
    }
    if (p->hp == p->maxHp) {
        cout << "HP sudah penuh.\n";
        return false;
    }
    p->item[0]--;
    p->hp += 40;
    if (p->hp > p->maxHp) p->hp = p->maxHp;
    cout << "Kamu minum Potion. HP jadi " << p->hp << ".\n";
    return true;
}

bool pakaiBom(Player* p, Monster* m) {
    if (p->item[1] <= 0) {
        cout << "Bom habis!\n";
        return false;
    }
    p->item[1]--;
    m->hp -= 30;
    if (m->hp < 0) m->hp = 0;
    cout << "BOOM! Bom meledak, " << m->nama << " kena 30 damage.\n";
    return true;
}

// Return: 1 = menang, 0 = kalah, 2 = kabur
int bertarung(Player* p, Monster* m) {
    cout << "\n>>> " << m->nama << " muncul! <<<\n";

    while (p->hp > 0 && m->hp > 0) {
        tampilStatus(p);
        cout << "Musuh: " << m->nama << " (HP: " << m->hp << "/" << m->maxHp << ")\n\n";
        cout << "1. Serang\n2. Pakai Potion\n3. Lempar Bom\n4. Kabur\nPilih: ";
        int pilihan = inputAngka();
        bool giliranTerpakai = true;

        switch (pilihan) {
            case 1:
                serang(p, m);
                break;
            case 2:
                giliranTerpakai = pakaiPotion(p);
                break;
            case 3:
                giliranTerpakai = pakaiBom(p, m);
                break;
            case 4:
                if (acak(1, 100) <= 50) {
                    cout << "Kamu berhasil kabur!\n";
                    return 2;
                }
                cout << "Gagal kabur!\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
                giliranTerpakai = false;
        }

        // Giliran monster kalau masih hidup dan giliran kita kepakai
        if (giliranTerpakai && m->hp > 0) {
            monsterSerang(m, p);
        }
        cout << "\n";
    }

    return (p->hp > 0) ? 1 : 0;
}

// ---------------------- SAVE / LOAD -----------------------
bool simpanGame(const Player* p) {
    ofstream file(FILE_SAVE.c_str());
    if (!file.is_open()) {
        cout << "Gagal membuat file save.\n";
        return false;
    }
    file << p->nama << " " << p->hp << " " << p->maxHp << " "
         << p->dmgMin << " " << p->dmgMax << " "
         << p->level << " " << p->exp << " " << p->expNext << " "
         << p->item[0] << " " << p->item[1] << " " << p->lantai << "\n";
    file.close();
    cout << "Game tersimpan di " << FILE_SAVE << ".\n";
    return true;
}

bool loadGame(Player* p) {
    ifstream file(FILE_SAVE.c_str());
    if (!file.is_open()) {
        cout << "Belum ada data save.\n";
        return false;
    }
    file >> p->nama >> p->hp >> p->maxHp
         >> p->dmgMin >> p->dmgMax
         >> p->level >> p->exp >> p->expNext
         >> p->item[0] >> p->item[1] >> p->lantai;
    bool ok = !file.fail();
    file.close();
    if (!ok) cout << "File save rusak.\n";
    return ok;
}

// ---------------------- REKURSIF: LANTAI ------------------
// Return: 1 = berhasil kabur dari dungeon, 0 = mati, 2 = kembali ke menu
int masukLantai(Player* p, int lantai) {
    if (lantai > TOTAL_LANTAI) {          // base case: semua lantai selesai
        return 1;
    }

    p->lantai = lantai;
    cout << "\n==========================================\n";
    cout << "              LANTAI " << lantai << (lantai == TOTAL_LANTAI ? " (BOSS)" : "") << "\n";
    cout << "==========================================\n";

    Monster m = DAFTAR_MONSTER[lantai - 1];
    int hasil = bertarung(p, &m);

    if (hasil == 0) return 0;
    if (hasil == 2) return 2;

    // Menang
    cout << m.nama << " dikalahkan!\n";
    p->exp += m.expReward;
    if (m.expReward > 0) cout << "Dapat " << m.expReward << " EXP.\n";
    cekLevelUp(p);

    // Hadiah item acak
    if (acak(1, 100) <= 60) {
        int idx = acak(0, JUMLAH_ITEM - 1);
        p->item[idx]++;
        cout << "Kamu menemukan 1 " << NAMA_ITEM[idx] << "!\n";
    }

    if (lantai == TOTAL_LANTAI) {
        return masukLantai(p, lantai + 1);   // memicu base case
    }

    // Menu antar lantai
    cout << "\n1. Lanjut ke lantai berikutnya\n2. Simpan game\n3. Kembali ke menu utama\nPilih: ";
    int pilih = inputAngka();
    while (pilih == 2) {
        p->lantai = lantai + 1;
        simpanGame(p);
        cout << "Pilih (1 lanjut / 3 menu): ";
        pilih = inputAngka();
    }
    if (pilih == 3) {
        p->lantai = lantai + 1;
        return 2;
    }

    return masukLantai(p, lantai + 1);       // rekursif ke lantai selanjutnya
}

// ---------------------- MAIN ------------------------------
void jalankanGame(Player* p) {
    int hasil = masukLantai(p, p->lantai);

    if (hasil == 1) {
        cout << "\n##########################################\n";
        cout << "  SELAMAT " << p->nama << "! KAMU BERHASIL KABUR DARI DUNGEON!\n";
        cout << "##########################################\n";
    } else if (hasil == 0) {
        cout << "\n=== GAME OVER === " << p->nama << " gugur di lantai " << p->lantai << ".\n";
    }
}

int main() {
    initAcak();
    int pilihan = 0;

    do {
        cout << "\n=== DUNGEON ESCAPE ===\n";
        cout << "1. Mulai Baru\n2. Lanjut (Load)\n3. Keluar\nPilih: ";
        pilihan = inputAngka();

        if (pilihan == 1) {
            string nama;
            cout << "Nama pahlawan (satu kata): ";
            cin >> nama;
            cin.ignore(10000, '\n');
            Player p = buatPlayer(nama);
            cout << "\nKamu terjebak di dungeon " << TOTAL_LANTAI
                 << " lantai. Kalahkan semua monster untuk kabur!\n";
            jalankanGame(&p);
        } else if (pilihan == 2) {
            Player p;
            if (loadGame(&p)) {
                cout << "Selamat datang kembali, " << p.nama << "!\n";
                jalankanGame(&p);
            }
        } else if (pilihan != 3) {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 3);

    cout << "Terima kasih sudah bermain!\n";
    return 0;
}