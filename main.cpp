#include "kejuaraan.h"

int main() {
    ListParent LP;
    ListChild LC;
    ListRelasi LR;

    createListParent(LP);
    createListChild(LC);
    createListRelasi(LR);

    adrParent P1 = alokasiParent({"108092500027", "Esya Firman Febriansah", "Telkom University Surabaya", 19});
    adrParent P2 = alokasiParent({"108092500015", "Amalia Khansa Kamini", "Telkom University Surabaya", 19});
    insertFirstParent(LP, P1);
    insertFirstParent(LP, P2);

    adrChild C1 = alokasiChild({"K01", "Capture The Flag (CTF)", "Keamanan Siber", 2026});
    adrChild C2 = alokasiChild({"K02", "UI/UX Design Challenge", "Desain & Kreatif", 2026});
    insertLastChild(LC, C1);
    insertLastChild(LC, C2);

    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P1, C1));
    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P1, C2));
    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P2, C2));

    int pilihan;
    string idTarget;

    do {
        cout << "\n============================================================" << endl;
        cout << "     APLIKASI PENGELOLAAN DATA KEJUARAAN DAN PERLOMBAAN     " << endl;
        cout << "============================================================" << endl;
        cout << "1. Tambah Data Peserta" << endl;
        cout << "2. Tambah Data Kejuaraan" << endl;
        cout << "3. Daftarkan Peserta ke Kejuaraan" << endl;
        cout << "4. Hapus Data Peserta" << endl;
        cout << "5. Hapus Data Kejuaraan" << endl;
        cout << "6. Tampilkan Seluruh Peserta dan Kejuaraannya" << endl;
        cout << "7. Tampilkan Peserta Berdasarkan Kejuaraan" << endl;
        cout << "8. Tampilkan Kejuaraan Berdasarkan Peserta" << endl;
        cout << "9. Tampilkan Kejuaraan Terfavorit & Peserta Tersedikit" << endl;
        cout << "0. Keluar" << endl;
        cout << "============================================================" << endl;
        cout << "Pilih menu : ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }
        cout << endl;

        switch (pilihan) {
            case 1: tambahPeserta(LP); break;
            case 2: tambahKejuaraan(LC); break;
            case 3: tambahRelasi(LP, LC, LR); break;
            case 4:
                cout << "Masukkan ID Peserta yang akan dihapus : ";
                getline(cin >> ws, idTarget);
                deleteParent(LP, LR, idTarget);
                break;
            case 5:
                cout << "Masukkan ID Kejuaraan yang akan dihapus : ";
                getline(cin >> ws, idTarget);
                deleteChild(LC, LR, idTarget);
                break;
            case 6: showAllPesertaKejuaraan(LP, LR); break;
            case 7: showPesertaByKejuaraan(LC, LR); break;
            case 8: showKejuaraanByPeserta(LP, LR); break;
            case 9: showStatistik(LP, LC, LR); break;
            case 0: cout << "Program selesai. Terima kasih." << endl; break;
            default: cout << "Pilihan menu tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}