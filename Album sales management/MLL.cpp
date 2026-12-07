#include "MLL.h"
#include <iomanip> 

void createListParent(ListParent &L) {
    L.first = NULL;
}

void createListChild(ListChild &L) {
    L.first = NULL;
    L.last  = NULL;
}

bool isEmptyParent(ListParent L) {
    return L.first == NULL;
}

bool isEmptyChild(ListChild L) {
    return L.first == NULL;
}

adrParent createParent(Grup x){
    adrParent P = new ElmParent;
    P->info = x;
    P->next = NULL;
    createListChild(P->child);
    return P;
}

adrParent findParent(ListParent L, string namaGrup){
    adrParent P = L.first;
    while (P != NULL && P->info.namaGrup != namaGrup) {
        P = P->next;
    }
    return P;
}

void insertParent(ListParent &L, adrParent P){
    if (P != NULL) {
        if (findParent(L, P->info.namaGrup) != NULL) {
            cout << "Grup " << P->info.namaGrup << " sudah ada, ditolak" << endl;
            delete P;
        } else {
            if (isEmptyParent(L)) {
                L.first = P;
            } else {
                adrParent Q = L.first;
                while (Q->next != NULL) {
                    Q = Q->next;
                }
                Q->next = P;
            }
        }
    }
}

void deleteParent(ListParent &L, string namaGrup, adrParent &P){
    P = NULL;
    if (isEmptyParent(L)) {
        cout << "List parent kosong, tidak ada yang dihapus" << endl;
    } else {
        // cari node + node sebelumnya
        adrParent Prev = NULL;
        P = L.first;
        while (P != NULL && P->info.namaGrup != namaGrup) {
            Prev = P;
            P = P->next;
        }

        if (P == NULL) {
            cout << "Grup " << namaGrup << " tidak ditemukan" << endl;
        } else {
            // lepas dari list
            if (Prev == NULL) {
                L.first = P->next;        // hapus elemen pertama
            } else {
                Prev->next = P->next;     // hapus tengah / terakhir
            }
            P->next = NULL;
            // bebaskan semua child
            adrChild C = P->child.first;
            while (C != NULL) {
                adrChild hapus = C;
                C = C->next;              // simpan next DULU sebelum delete
                delete hapus;
            }
            P->child.first = NULL;
            P->child.last  = NULL;
            // bebaskan parent
            cout << "Grup " << P->info.namaGrup << " dihapus" << endl;
            delete P;
            P = NULL;
        }
    }
}

void printParent(ListParent L){
    if (isEmptyParent(L)) {
        cout << "List parent kosong" << endl;
        return;
    }
    adrParent P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". " << P->info.namaGrup
        << " | " << P->info.agensi << endl;
        P = P->next;
        no++;
    }
}

adrChild createChild(Album x){
    adrChild C = new ElmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

adrChild findChild(adrParent P, string judulAlbum){
    adrChild C = NULL;
    if (P != NULL) {
        C = P->child.first;
        while (C != NULL && C->info.judulAlbum != judulAlbum) {
            C = C->next;
        }
    }
    return C;
}

void insertChild(adrParent P, adrChild C){
    if (C != NULL) {
        if (P == NULL) {
            cout << "Grup tidak valid, album " << C->info.judulAlbum << " ditolak" << endl;
            delete C;
        } else if (findChild(P, C->info.judulAlbum) != NULL) {
            cout << "Album " << C->info.judulAlbum << " sudah ada " << endl;
            delete C;
        } else if (C->info.totalPenjualan < 0) {
            cout << "Total penjualan tidak boleh negatif, album " << C->info.judulAlbum << " ditolak" << endl;
            delete C;
        } else {
            if (isEmptyChild(P->child)) {
                P->child.first = C;            // album pertama
                P->child.last  = C;
            } else {
                P->child.last->next = C;       // sambung di belakang album terakhir
                P->child.last = C;             // last pindah ke album baru
            }
        }
    }
}

void deleteChild(adrParent P, string judulAlbum, adrChild &C){
    C = NULL;
    if (P == NULL) {
        cout << "Grup tidak valid" << endl;
    } else if (isEmptyChild(P->child)) {
        cout << "Grup " << P->info.namaGrup << " belum punya album, tidak ada yang dihapus" << endl;
    } else {
        // cari album + album sebelumnya
        adrChild Prev = NULL;
        C = P->child.first;
        while (C != NULL && C->info.judulAlbum != judulAlbum) {
            Prev = C;
            C = C->next;
        }

        if (C == NULL) {
            cout << "Album " << judulAlbum << " tidak ditemukan di grup "
                 << P->info.namaGrup << endl;
        } else {
            if (Prev == NULL) {
                P->child.first = C->next;              // hapus album pertama
                if (P->child.first == NULL) {
                    P->child.last = NULL;              // list child jadi kosong
                }
            } else {
                Prev->next = C->next;                  // hapus tengah / terakhir
                if (C == P->child.last) {
                    P->child.last = Prev;              // yang dihapus ternyata terakhir
                }
            }
            cout << "Album " << C->info.judulAlbum << " dihapus dari grup "
                 << P->info.namaGrup << endl;
            delete C;
            C = NULL;
        }
    }
}

void printChild(adrParent P){
    if (P == NULL) {
        cout << "Grup tidak valid" << endl;
    } else if (isEmptyChild(P->child)) {
        cout << "   (belum ada album)" << endl;
    } else {
        adrChild C = P->child.first;
        int no = 1;
        while (C != NULL) {
            cout << "   " << no << ". " << C->info.judulAlbum
                 << " | " << C->info.tahunRilis
                 << " | " << C->info.totalPenjualan << " unit" << endl;
            C = C->next;
            no++;
        }
    }
}

int totalPenjualan(adrParent P){
    int total = 0;
    if (P != NULL) {
        adrChild C = P->child.first;
        while (C != NULL) {
            total = total + C->info.totalPenjualan;
            C = C->next;
        }
    }
    return total;
}

int totalPenjualanSemua(ListParent L){
    int total = 0;
    adrParent P = L.first;
    while (P != NULL) {
        total = total + totalPenjualan(P);
        P = P->next;
    }
    return total;
}

adrChild albumTerlaris(adrParent P){
    adrChild terlaris = NULL;
    if (P != NULL) {
        adrChild C = P->child.first;
        while (C != NULL) {
            if (terlaris == NULL || C->info.totalPenjualan > terlaris->info.totalPenjualan) {
                terlaris = C;
            }
            C = C->next;
        }
    }
    return terlaris;
}

void updateChild(adrParent P, string judulAlbum, int tambahan){
    if (P == NULL) {
        cout << "Grup tidak valid, update dibatalkan" << endl;
    } else {
        adrChild C = findChild(P, judulAlbum);
        if (C == NULL) {
            cout << "Album " << judulAlbum << " tidak ditemukan di grup "
                 << P->info.namaGrup << ", tidak bisa diupdate" << endl;
        } else if (tambahan <= 0) {
            cout << "Jumlah tambahan harus lebih dari 0, update dibatalkan" << endl;
        } else {
            C->info.totalPenjualan = C->info.totalPenjualan + tambahan;
            cout << "Penjualan album " << C->info.judulAlbum << " (" << P->info.namaGrup
                 << ") bertambah " << tambahan << " unit, total sekarang "
                 << C->info.totalPenjualan << " unit" << endl;
        }
    }
}

void printAll(ListParent L){
    // garis tabel disimpan sebagai string biasa (bukan fungsi)
    // lebar isi tabel = 52 karakter di antara dua tanda '|'
    string garisPenuh = "+" + string(52, '-') + "+";
    string garisKolom = "+" + string(4, '-') + "+" + string(24, '-') + "+"
                      + string(7, '-') + "+" + string(14, '-') + "+";

    if (isEmptyParent(L)) {
        cout << "List parent kosong" << endl;
    } else {
        adrParent P = L.first;
        int nomorGrup = 1;
        string teks;           // dipakai untuk baris teks panjang
        string judulAlbum;     // dipakai untuk judul album yang mungkin kepanjangan

        while (P != NULL) {
            // ---- judul grup ----
            teks = to_string(nomorGrup) + ". " + P->info.namaGrup + " | " + P->info.agensi;
            if (teks.length() > 50) {
                teks = teks.substr(0, 48) + "..";
            }
            cout << garisPenuh << endl;
            cout << "| " << left << setw(50) << teks << " |" << endl;

            if (isEmptyChild(P->child)) {
                // ---- grup tanpa album ----
                cout << garisPenuh << endl;
                cout << "| " << left << setw(50) << "(belum ada album)" << " |" << endl;
            } else {
                // ---- header kolom ----
                cout << garisKolom << endl;
                cout << "| " << left << setw(2) << "No"
                     << " | " << left << setw(22) << "Judul Album"
                     << " | " << left << setw(5) << "Tahun"
                     << " | " << right << setw(12) << "Terjual" << " |" << endl;
                cout << garisKolom << endl;

                // ---- isi: album-album milik grup ----
                adrChild C = P->child.first;
                int no = 1;
                while (C != NULL) {
                    judulAlbum = C->info.judulAlbum;
                    if (judulAlbum.length() > 22) {
                        judulAlbum = judulAlbum.substr(0, 20) + "..";
                    }
                    cout << "| " << right << setw(2) << no
                         << " | " << left << setw(22) << judulAlbum
                         << " | " << right << setw(5) << C->info.tahunRilis
                         << " | " << right << setw(12) << C->info.totalPenjualan << " |" << endl;
                    C = C->next;
                    no++;
                }

                // ---- ringkasan grup ----
                cout << garisPenuh << endl;
                teks = "Total penjualan grup : " + to_string(totalPenjualan(P)) + " unit";
                cout << "| " << left << setw(50) << teks << " |" << endl;

                adrChild terlaris = albumTerlaris(P);      // aman, grup ini pasti punya album
                judulAlbum = terlaris->info.judulAlbum;
                if (judulAlbum.length() > 22) {
                    judulAlbum = judulAlbum.substr(0, 20) + "..";
                }
                teks = "Album terlaris       : " + judulAlbum
                       + " (" + to_string(terlaris->info.totalPenjualan) + " unit)";
                if (teks.length() > 50) {
                    teks = teks.substr(0, 48) + "..";
                }
                cout << "| " << left << setw(50) << teks << " |" << endl;
            }
            cout << garisPenuh << endl;
            cout << endl;
            P = P->next;
            nomorGrup++;
        }

        // ---- total keseluruhan ----
        teks = "TOTAL PENJUALAN KESELURUHAN : " + to_string(totalPenjualanSemua(L)) + " unit";
        cout << garisPenuh << endl;
        cout << "| " << left << setw(50) << teks << " |" << endl;
        cout << garisPenuh << endl;
    }
}

void isiDataDummy(ListParent &L){
    adrParent P;

    // ----- Parent (grup) -----
    insertParent(L, createParent({"AESPA", "SM Entertainment"}));
    insertParent(L, createParent({"NewJeans", "ADOR"}));
    insertParent(L, createParent({"Lngshot", "More Vision"}));
    insertParent(L, createParent({"TWS", "Pledis Entertainment"}));

    // ----- Child (album) per grup -----
    P = findParent(L, "AESPA");
    insertChild(P, createChild({"Girls", 2022, 1126068}));
    insertChild(P, createChild({"MY WORLD", 2023, 1698784}));

    P = findParent(L, "NewJeans");
    insertChild(P, createChild({"OMG", 2023, 701241}));
    insertChild(P, createChild({"Get Up", 2023, 1650181}));

    P = findParent(L, "Lngshot");
    insertChild(P, createChild({"SHOT CALLERS", 2026, 43501}));
    insertChild(P, createChild({"S.W.I.S.H.", 2026, 380000}));

    P = findParent(L, "TWS");
    insertChild(P, createChild({"Sparkling Blue", 2024, 260881}));
    insertChild(P, createChild({"NO TRAGEDY", 2026, 1112770}));
}

void createListAkun(ListAkun &L){
    L.first = NULL;
}

adrAkun createAkun(Akun x){
    adrAkun A = new ElmAkun;
    A->info = x;
    A->next = NULL;
    return A;
}

adrAkun findAkun(ListAkun L, string username){
    adrAkun A = L.first;
    while (A != NULL && A->info.username != username) {
        A = A->next;
    }
    return A;
}

void insertAkun(ListAkun &L, adrAkun A){
    if (A != NULL) {
        if (findAkun(L, A->info.username) != NULL) {
            cout << "Username " << A->info.username << " sudah terdaftar, ditolak" << endl;
            delete A;
        } else {
            if (L.first == NULL) {
                L.first = A;
            } else {
                adrAkun Q = L.first;
                while (Q->next != NULL) {
                    Q = Q->next;
                }
                Q->next = A;
            }
        }
    }
}

bool cekLogin(ListAkun L, string username, string password){
    bool cocok = false;
    adrAkun A = findAkun(L, username);
    if (A != NULL) {
        cocok = (A->info.password == password);
    }
    return cocok;
}

void isiAkunDummy(ListAkun &L){
    insertAkun(L, createAkun({"azhar", "1234"}));
    insertAkun(L, createAkun({"alicha", "1234"}));
}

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
