#include "MLL.h"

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
        << " | " << P->info.agensi;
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

void     printChild(adrParent P){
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
