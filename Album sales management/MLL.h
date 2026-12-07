
// ============================================================
//  mll.h  -  ADT Multi Linked List (List to List)
//  Studi kasus : Music Album Sales Management
//  Parent      : Grup  (namaGrup, agensi, tahunDebut)
//  Child       : Album (judulAlbum, tahunRilis, totalPenjualan)
// ============================================================
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

struct Grup {                    // info parent
    string namaGrup;             // kunci parent
    string agensi;
};

struct Album {                   // info child
    string judulAlbum;           // kunci child (unik dalam satu grup)
    int    tahunRilis;           // dasar urutan child
    int    totalPenjualan;       // >= 0
};

typedef struct ElmParent *adrParent;
typedef struct ElmChild  *adrChild;

struct ElmChild {                // elemen child (album)
    Album    info;
    adrChild next;
};

struct ListChild {               // list child (milik tiap grup)
    adrChild first;
    adrChild last;
};

struct ElmParent {               // elemen parent (grup)
    Grup      info;
    ListChild child;             // penghubung ke list child miliknya
    adrParent next;
};

struct ListParent {              // list utama
    adrParent first;
};

typedef struct ElmAkun *adrAkun;

struct Akun    {
    string username;
    string password;
};

struct ElmAkun {
    Akun info;
    adrAkun next;
};     // elemen

struct ListAkun{
    adrAkun first;
};               // list: cuma first, seperti ListParent

// ------------------------------------------------------------
//  Inisialisasi dan pengecekan list
// ------------------------------------------------------------
void createListParent(ListParent &L);
void createListChild(ListChild &L);
bool isEmptyParent(ListParent L);
bool isEmptyChild(ListChild L);

// ------------------------------------------------------------
//  Operasi wajib: Parent List
// ------------------------------------------------------------
adrParent createParent(Grup x);
void      insertParent(ListParent &L, adrParent P);   // false jika namaGrup sudah ada
void      deleteParent(ListParent &L, string namaGrup, adrParent &P);
adrParent findParent(ListParent L, string namaGrup);  // NULL jika tidak ditemukan
void      printParent(ListParent L);

// ------------------------------------------------------------
//  Operasi wajib: Child List
// ------------------------------------------------------------
adrChild createChild(Album x);
void     insertChild(adrParent P, adrChild C);        
void     deleteChild(adrParent P, string judulAlbum, adrChild &C);
adrChild findChild(adrParent P, string judulAlbum);   // NULL jika tidak ditemukan
void     printChild(adrParent P);

// ------------------------------------------------------------
//  Tampilkan seluruh struktur
// ------------------------------------------------------------
void printAll(ListParent L);
void isiDataDummy(ListParent &L);
// ------------------------------------------------------------
//  Fitur tambahan (opsional) - aktifkan nanti saat implementasi
// ------------------------------------------------------------
// int      countChild(adrParent P);
int totalPenjualan(adrParent P);
int totalPenjualanSemua(ListParent L);
adrChild albumTerlaris(adrParent P);
void     updateChild(adrParent P, string judulAlbum, int penjualanBaru);

void    createListAkun(ListAkun &L);
adrAkun createAkun(Akun x);
void    insertAkun(ListAkun &L, adrAkun A);              // insert last, tolak username kembar
adrAkun findAkun(ListAkun L, string username);           // NULL jika tidak ada
bool    cekLogin(ListAkun L, string username, string password);
void    isiAkunDummy(ListAkun &L);                       // azhar dan alicha (pw: 1234)
// void     rankingGrup(ListParent L);
// void     penjualanTertinggiPerTahun(ListParent L, int tahun);
// void     trenPenjualan(adrParent P);
// adrChild findAlbumLintasGrup(ListParent L, string judulAlbum, adrParent &P);
// void     rekapPenjualan(ListParent L);

// ------------------------------------------------------------
//  Antarmuka: tampilan, input, login, dan menu (dipindahkan dari main.cpp)
// ------------------------------------------------------------
// --- pesan status ---
void      pesanOk(string t);
void      pesanGagal(string t);
void      pesanInfo(string t);

// --- kotak / box ---
void      garisBox(char c);
void      barisBox(string teks);
void      tengahBox(string teks);
void      kiriKananBox(string kiri, string kanan);
void      judulMenu(string teks);
void      banner();

// --- input yang aman ---
string    kecil(string s);
string    rapikan(string s);
string    bacaBaris(string prompt);
string    bacaTeks(string prompt);
int       bacaAngka(string prompt, int minimal, int maksimal);
bool      tanya(string prompt);
void      tungguEnter();

// --- fungsi bantu data ---
int       hitungGrup(ListParent L);
int       hitungAlbum(adrParent P);
string    samakanNama(ListParent L, string input);
string    samakanJudul(adrParent P, string input);
adrParent pilihGrup(ListParent L);
void      formAlbum(adrParent P);

// --- login ---
bool      halamanLogin(ListAkun &LA, string &userAktif);

// --- menu ---
void      tampilMenu(string user, ListParent L);
void      menuTambahGrup(ListParent &L);
void      menuTambahAlbum(ListParent &L);
void      menuGrupDanAlbum(ListParent &L);
void      menuUpdatePenjualan(ListParent &L);
void      menuTampilSemua(ListParent L);
void      menuLihatAlbum(ListParent L);
void      menuCari(ListParent L);
void      menuHapus(ListParent &L);

#endif // MLL_H
