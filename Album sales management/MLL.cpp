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
