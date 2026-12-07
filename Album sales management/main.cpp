#include <iostream>
#include <iomanip>
#include "MLL.h"
using namespace std;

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
