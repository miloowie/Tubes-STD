#include <iostream>
#include <iomanip>
#include "MLL.h"
using namespace std;

// ============================================================
//  PENGATURAN TAMPILAN
// ============================================================
const int LEBAR = 52;     // lebar isi kotak (sama dengan lebar tabel printAll)

// ============================================================
//  PESAN STATUS
// ============================================================
void pesanOk(string t)    { cout << "  [ OK ] " << t << endl; }
void pesanGagal(string t) { cout << "  [ !! ] " << t << endl; }
void pesanInfo(string t)  { cout << "  [ i  ] " << t << endl; }

// ============================================================
//  KOTAK / BOX
// ============================================================
void garisBox(char c) {
    cout << "+" << string(LEBAR, c) << "+" << endl;
}

void barisBox(string teks) {
    if ((int)teks.length() > LEBAR - 2) {
        teks = teks.substr(0, LEBAR - 2);
    }
    cout << "| " << left << setw(LEBAR - 2) << teks << " |" << endl;
}

void tengahBox(string teks) {
    int sisa = LEBAR - (int)teks.length();
    if (sisa < 0) sisa = 0;
    int kiri = sisa / 2;
    int kanan = sisa - kiri;
    cout << "|" << string(kiri, ' ') << teks << string(kanan, ' ') << "|" << endl;
}

void kiriKananBox(string kiri, string kanan) {
    int spasi = LEBAR - 2 - (int)kiri.length() - (int)kanan.length();
    if (spasi < 1) spasi = 1;
    cout << "| " << kiri << string(spasi, ' ') << kanan << " |" << endl;
}

void judulMenu(string teks) {
    cout << endl;
    garisBox('=');
    tengahBox(teks);
    garisBox('=');
}

void banner() {
    cout << endl;
    garisBox('=');
    tengahBox("");
    tengahBox("M U S I C   A L B U M   S A L E S");
    tengahBox("M A N A G E M E N T   S Y S T E M");
    tengahBox("");
    tengahBox("Sistem Data Penjualan Album Musik");
    tengahBox("- Portal Karyawan -");
    tengahBox("");
    garisBox('=');
}

// ============================================================
//  INPUT (aman terhadap salah ketik)
// ============================================================
string kecil(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + ('a' - 'A');
        }
    }
    return s;
}

string rapikan(string s) {
    string hasil = "";
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal != string::npos) {
        size_t akhir = s.find_last_not_of(" \t\r\n");
        hasil = s.substr(awal, akhir - awal + 1);
    }
    return hasil;
}

string bacaBaris(string prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

string bacaTeks(string prompt) {
    string s = rapikan(bacaBaris(prompt));
    while (s == "") {
        pesanGagal("Tidak boleh kosong.");
        s = rapikan(bacaBaris(prompt));
    }
    return s;
}

int bacaAngka(string prompt, int minimal, int maksimal) {
    int hasil = 0;
    bool valid = false;
    while (!valid) {
        string s = rapikan(bacaBaris(prompt));
        bool angka = (s != "" && s.length() <= 10);
        bool negatif = false;
        size_t mulai = 0;
        long long nilai = 0;

        if (angka && s[0] == '-') {
            negatif = true;
            mulai = 1;
            if (s.length() == 1) angka = false;
        }
        for (size_t i = mulai; i < s.length() && angka; i++) {
            if (s[i] < '0' || s[i] > '9') {
                angka = false;
            } else {
                nilai = nilai * 10 + (s[i] - '0');
            }
        }

        if (!angka) {
            pesanGagal("Masukkan angka yang valid.");
        } else {
            if (negatif) nilai = -nilai;
            if (nilai < minimal || nilai > maksimal) {
                pesanGagal("Angka harus antara " + to_string(minimal) + " dan " + to_string(maksimal) + ".");
            } else {
                hasil = (int)nilai;
                valid = true;
            }
        }
    }
    return hasil;
}

bool tanya(string prompt) {
    bool jawaban = false;
    bool valid = false;
    while (!valid) {
        string s = kecil(rapikan(bacaBaris(prompt)));
        if (s == "y" || s == "ya") {
            jawaban = true;
            valid = true;
        } else if (s == "n" || s == "t" || s == "tidak") {
            jawaban = false;
            valid = true;
        } else {
            pesanGagal("Jawab dengan y atau n.");
        }
    }
    return jawaban;
}

void tungguEnter() {
    bacaBaris("\n  Tekan Enter untuk kembali ke menu...");
}

// ============================================================
//  FUNGSI BANTU DATA (bukan bagian ADT)
// ============================================================
int hitungGrup(ListParent L) {
    int n = 0;
    adrParent P = L.first;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    return n;
}

int hitungAlbum(adrParent P) {
    int n = 0;
    adrChild C = P->child.first;
    while (C != NULL) {
        n++;
        C = C->next;
    }
    return n;
}

// Mencocokkan nama tanpa peduli huruf besar/kecil, hasilnya nama asli di list
string samakanNama(ListParent L, string input) {
    string hasil = input;
    bool ketemu = false;
    adrParent Q = L.first;
    while (Q != NULL && !ketemu) {
        if (kecil(Q->info.namaGrup) == kecil(input)) {
            hasil = Q->info.namaGrup;
            ketemu = true;
        }
        Q = Q->next;
    }
    return hasil;
}

string samakanJudul(adrParent P, string input) {
    string hasil = input;
    bool ketemu = false;
    adrChild C = P->child.first;
    while (C != NULL && !ketemu) {
        if (kecil(C->info.judulAlbum) == kecil(input)) {
            hasil = C->info.judulAlbum;
            ketemu = true;
        }
        C = C->next;
    }
    return hasil;
}

// Langkah "pilih grup dulu": tampilkan daftar, minta nama, cari. NULL jika gagal.
adrParent pilihGrup(ListParent L) {
    adrParent P = NULL;
    if (isEmptyParent(L)) {
        pesanGagal("Belum ada grup. Tambahkan grup lebih dulu (menu 1).");
    } else {
        cout << endl << "  Daftar grup:" << endl;
        printParent(L);
        cout << endl;
        string nama = samakanNama(L, bacaTeks("  Nama grup : "));
        P = findParent(L, nama);
        if (P == NULL) {
            pesanGagal("Grup '" + nama + "' tidak ditemukan.");
        }
    }
    return P;
}

// Form isi album untuk sebuah grup yang sudah dipilih
void formAlbum(adrParent P) {
    string judul = bacaTeks("  Judul album             : ");
    string asli = samakanJudul(P, judul);
    if (findChild(P, asli) != NULL) {
        pesanGagal("Album '" + asli + "' sudah ada di grup " + P->info.namaGrup + ".");
    } else {
        int tahun = bacaAngka("  Tahun rilis             : ", 1900, 2100);
        int jual  = bacaAngka("  Penjualan awal (unit)   : ", 0, 100000000);
        insertChild(P, createChild({judul, tahun, jual}));
        pesanOk("Album '" + judul + "' ditambahkan ke grup " + P->info.namaGrup + ".");
    }
}

// ============================================================
//  LOGIN
// ============================================================
bool halamanLogin(ListAkun &LA, string &userAktif) {
    bool masuk = false;
    bool batal = false;
    int percobaan = 0;

    banner();
    judulMenu("LOGIN KARYAWAN");
    pesanInfo("Masukkan username dan password Anda.");

    while (!masuk && !batal && percobaan < 3) {
        cout << endl;
        string user = kecil(bacaTeks("  Username : "));

        if (findAkun(LA, user) == NULL) {
            pesanInfo("Akun '" + user + "' belum terdaftar.");
            if (tanya("  Mau daftar akun baru? (y/n) : ")) {
                string p1 = bacaTeks("  Buat password   : ");
                string p2 = bacaTeks("  Ulangi password : ");
                while (p1 != p2) {
                    pesanGagal("Password tidak sama, coba lagi.");
                    p1 = bacaTeks("  Buat password   : ");
                    p2 = bacaTeks("  Ulangi password : ");
                }
                insertAkun(LA, createAkun({user, p1}));
                pesanOk("Akun berhasil dibuat. Selamat datang, " + user + "!");
                userAktif = user;
                masuk = true;
            } else {
                batal = true;
            }
        } else {
            string pass = bacaTeks("  Password : ");
            if (cekLogin(LA, user, pass)) {
                pesanOk("Login berhasil. Selamat datang, " + user + "!");
                userAktif = user;
                masuk = true;
            } else {
                percobaan++;
                if (percobaan < 3) {
                    pesanGagal("Password salah. Sisa percobaan: " + to_string(3 - percobaan));
                } else {
                    pesanGagal("Password salah 3 kali. Akses ditolak.");
                }
            }
        }
    }
    return masuk;
}

// ============================================================
//  MENU
// ============================================================
void tampilMenu(string user, ListParent L) {
    cout << endl;
    garisBox('=');
    tengahBox("MENU UTAMA");
    garisBox('=');
    kiriKananBox("Karyawan : " + user, "Grup terdaftar : " + to_string(hitungGrup(L)));
    kiriKananBox("", "Total terjual : " + to_string(totalPenjualanSemua(L)) + " unit");
    garisBox('-');
    barisBox("");
    barisBox("  [1]  Tambah Grup");
    barisBox("  [2]  Tambah Album (+ penjualan awal)");
    barisBox("  [3]  Tambah Grup + Album sekaligus");
    barisBox("  [4]  Update Penjualan Album");
    barisBox("  [5]  Tampilkan Semua Data (Tabel)");
    barisBox("  [6]  Daftar Grup & Album per Grup");
    barisBox("  [7]  Cari Grup / Album");
    barisBox("  [8]  Hapus Grup / Album");
    barisBox("");
    barisBox("  [0]  Logout & Keluar");
    barisBox("");
    garisBox('-');
}

void menuTambahGrup(ListParent &L) {
    judulMenu("TAMBAH GRUP");
    string nama = bacaTeks("  Nama grup : ");
    string asli = samakanNama(L, nama);
    if (findParent(L, asli) != NULL) {
        pesanGagal("Grup '" + asli + "' sudah ada, tidak bisa ditambahkan lagi.");
    } else {
        string agensi = bacaTeks("  Agensi    : ");
        insertParent(L, createParent({nama, agensi}));
        pesanOk("Grup '" + nama + "' berhasil ditambahkan.");
    }
}

void menuTambahAlbum(ListParent &L) {
    judulMenu("TAMBAH ALBUM");
    adrParent P = pilihGrup(L);
    if (P != NULL) {
        formAlbum(P);
    }
}

void menuGrupDanAlbum(ListParent &L) {
    judulMenu("TAMBAH GRUP + ALBUM");
    string nama = bacaTeks("  Nama grup : ");
    string asli = samakanNama(L, nama);
    if (findParent(L, asli) != NULL) {
        pesanGagal("Grup '" + asli + "' sudah ada. Pakai menu 2 untuk menambah album ke grup itu.");
    } else {
        string agensi = bacaTeks("  Agensi    : ");
        insertParent(L, createParent({nama, agensi}));
        pesanOk("Grup '" + nama + "' berhasil ditambahkan.");

        adrParent P = findParent(L, nama);
        bool lagi = tanya("\n  Tambah album untuk grup ini? (y/n) : ");
        while (lagi) {
            cout << endl;
            formAlbum(P);
            lagi = tanya("\n  Tambah album lagi? (y/n) : ");
        }
    }
}

void menuUpdatePenjualan(ListParent &L) {
    judulMenu("UPDATE PENJUALAN ALBUM");
    adrParent P = pilihGrup(L);
    if (P != NULL) {
        if (isEmptyChild(P->child)) {
            pesanGagal("Grup " + P->info.namaGrup + " belum punya album. Tambahkan album dulu (menu 2).");
        } else {
            cout << endl << "  Album milik " << P->info.namaGrup << ":" << endl;
            printChild(P);
            cout << endl;
            string judul = samakanJudul(P, bacaTeks("  Judul album                 : "));
            int tambah = bacaAngka("  Tambahan penjualan (unit)   : ", 1, 100000000);
            updateChild(P, judul, tambah);
        }
    }
}

void menuTampilSemua(ListParent L) {
    judulMenu("DATA SELURUH GRUP & ALBUM");
    cout << endl;
    printAll(L);
}

void menuLihatAlbum(ListParent L) {
    judulMenu("DAFTAR GRUP & ALBUM PER GRUP");
    adrParent P = pilihGrup(L);
    if (P != NULL) {
        cout << endl << "  Grup   : " << P->info.namaGrup << " | " << P->info.agensi << endl;
        cout << "  Album  :" << endl;
        printChild(P);
        if (!isEmptyChild(P->child)) {
            adrChild T = albumTerlaris(P);
            cout << endl;
            cout << "  Total penjualan grup : " << totalPenjualan(P) << " unit" << endl;
            cout << "  Album terlaris       : " << T->info.judulAlbum
                 << " (" << T->info.totalPenjualan << " unit)" << endl;
        }
    }
}

void menuCari(ListParent L) {
    judulMenu("CARI GRUP / ALBUM");
    barisBox("");
    barisBox("  [1]  Cari grup");
    barisBox("  [2]  Cari album di dalam grup");
    barisBox("");
    garisBox('-');
    int pilih = bacaAngka("  Pilih : ", 1, 2);
    cout << endl;

    if (pilih == 1) {
        if (isEmptyParent(L)) {
            pesanGagal("Belum ada grup.");
        } else {
            string nama = samakanNama(L, bacaTeks("  Nama grup yang dicari : "));
            adrParent P = findParent(L, nama);
            if (P == NULL) {
                pesanGagal("Grup '" + nama + "' tidak ditemukan.");
            } else {
                pesanOk("Grup ditemukan!");
                cout << "    Nama grup     : " << P->info.namaGrup << endl;
                cout << "    Agensi        : " << P->info.agensi << endl;
                cout << "    Jumlah album  : " << hitungAlbum(P) << endl;
                cout << "    Total terjual : " << totalPenjualan(P) << " unit" << endl;
            }
        }
    } else {
        adrParent P = pilihGrup(L);
        if (P != NULL) {
            string judul = samakanJudul(P, bacaTeks("  Judul album yang dicari : "));
            adrChild C = findChild(P, judul);
            if (C == NULL) {
                pesanGagal("Album '" + judul + "' tidak ditemukan di grup " + P->info.namaGrup + ".");
            } else {
                pesanOk("Album ditemukan!");
                cout << "    Judul album   : " << C->info.judulAlbum << endl;
                cout << "    Grup          : " << P->info.namaGrup << endl;
                cout << "    Tahun rilis   : " << C->info.tahunRilis << endl;
                cout << "    Terjual       : " << C->info.totalPenjualan << " unit" << endl;
            }
        }
    }
}

void menuHapus(ListParent &L) {
    judulMenu("HAPUS GRUP / ALBUM");
    barisBox("");
    barisBox("  [1]  Hapus grup (beserta semua albumnya)");
    barisBox("  [2]  Hapus album dari sebuah grup");
    barisBox("");
    garisBox('-');
    int pilih = bacaAngka("  Pilih : ", 1, 2);

    adrParent P = pilihGrup(L);
    if (P != NULL) {
        if (pilih == 1) {
            if (tanya("  Yakin hapus grup " + P->info.namaGrup + " beserta semua albumnya? (y/n) : ")) {
                adrParent dihapus;
                string nama = P->info.namaGrup;
                deleteParent(L, nama, dihapus);
            } else {
                pesanInfo("Penghapusan dibatalkan.");
            }
        } else {
            if (isEmptyChild(P->child)) {
                pesanGagal("Grup " + P->info.namaGrup + " belum punya album.");
            } else {
                cout << endl << "  Album milik " << P->info.namaGrup << ":" << endl;
                printChild(P);
                cout << endl;
                string judul = samakanJudul(P, bacaTeks("  Judul album yang dihapus : "));
                if (tanya("  Yakin hapus album " + judul + "? (y/n) : ")) {
                    adrChild dihapus;
                    deleteChild(P, judul, dihapus);
                } else {
                    pesanInfo("Penghapusan dibatalkan.");
                }
            }
        }
    }
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    ListParent L;
    ListAkun LA;
    string user;

    createListParent(L);
    createListAkun(LA);
    isiDataDummy(L);
    isiAkunDummy(LA);

    if (halamanLogin(LA, user)) {
        bool jalan = true;
        while (jalan) {
            tampilMenu(user, L);
            int pilih = bacaAngka("  Pilih menu : ", 0, 8);

            switch (pilih) {
                case 1: menuTambahGrup(L);       break;
                case 2: menuTambahAlbum(L);      break;
                case 3: menuGrupDanAlbum(L);     break;
                case 4: menuUpdatePenjualan(L);  break;
                case 5: menuTampilSemua(L);      break;
                case 6: menuLihatAlbum(L);       break;
                case 7: menuCari(L);             break;
                case 8: menuHapus(L);            break;
                case 0: jalan = false;           break;
            }

            if (jalan) {
                tungguEnter();
            }
        }
        cout << endl;
        garisBox('=');
        tengahBox("Sampai jumpa, " + user + "!");
        tengahBox("Terima kasih telah menggunakan sistem ini.");
        garisBox('=');
        cout << endl;
    } else {
        cout << endl;
        pesanInfo("Program dihentikan.");
        cout << endl;
    }

    return 0;
}
