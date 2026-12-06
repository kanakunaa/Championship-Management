#include "kejuaraan.h"

static string inputStr(string label) {
    string s;
    cout << label;
    getline(cin >> ws, s);
    return s;
}

static int inputInt(string label) {
    int val;
    cout << label;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka! " << label;
    }
    return val;
}

static void cetakPeserta(adrParent P) {
    cout << "[" << P->info.idPeserta << "] " << P->info.namaPeserta
         << " | Instansi: " << P->info.asalInstansi
         << " | Usia: " << P->info.usia;
}

static void cetakKejuaraan(adrChild C) {
    cout << "[" << C->info.idKejuaraan << "] " << C->info.namaKejuaraan
         << " | Kategori: " << C->info.kategori
         << " | Tahun: " << C->info.tahun;
}

static int hitungRelasi(ListRelasi LR, adrParent P, adrChild C) {
    int n = 0;
    for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
        if ((P != Nil && R->peserta == P) || (C != Nil && R->kejuaraan == C)) n++;
    }
    return n;
}

void createListParent(ListParent &LP) { LP.firstParent = Nil; }
void createListChild(ListChild &LC) { LC.firstChild = LC.lastChild = Nil; }
void createListRelasi(ListRelasi &LR) { LR.firstRelasi = Nil; }

adrParent alokasiParent(Peserta x) { return new ElmParent{x, Nil}; }
adrChild alokasiChild(Kejuaraan x) { return new ElmChild{x, Nil, Nil}; }
adrRelasi alokasiRelasi(adrParent P, adrChild C) { return new ElmRelasi{P, C, Nil}; }

void dealokasiParent(adrParent &P) { delete P; P = Nil; }
void dealokasiChild(adrChild &C) { delete C; C = Nil; }
void dealokasiRelasi(adrRelasi &R) { delete R; R = Nil; }

void insertFirstParent(ListParent &LP, adrParent P) {
    P->next = LP.firstParent;
    LP.firstParent = P;
}

void insertLastChild(ListChild &LC, adrChild C) {
    if (LC.firstChild == Nil) {
        LC.firstChild = LC.lastChild = C;
    } else {
        C->prev = LC.lastChild;
        LC.lastChild->next = C;
        LC.lastChild = C;
    }
}

void insertAfterRelasi(ListRelasi &LR, adrRelasi Prec, adrRelasi R) {
    if (LR.firstRelasi == Nil) {
        LR.firstRelasi = R;
    } else if (Prec != Nil) {
        R->next = Prec->next;
        Prec->next = R;
    }
}

adrParent searchParent(ListParent LP, string idPeserta) {
    for (adrParent P = LP.firstParent; P != Nil; P = P->next) {
        if (P->info.idPeserta == idPeserta) return P;
    }
    return Nil;
}

adrChild searchChild(ListChild LC, string idKejuaraan) {
    for (adrChild C = LC.firstChild; C != Nil; C = C->next) {
        if (C->info.idKejuaraan == idKejuaraan) return C;
    }
    return Nil;
}

adrRelasi searchRelasi(ListRelasi LR, adrParent P, adrChild C) {
    for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
        if (R->peserta == P && R->kejuaraan == C) return R;
    }
    return Nil;
}

void deleteRelasiByEntity(ListRelasi &LR, adrParent P, adrChild C) {
    adrRelasi R = LR.firstRelasi, Prec = Nil;
    while (R != Nil) {
        adrRelasi Next = R->next;
        if ((P != Nil && R->peserta == P) || (C != Nil && R->kejuaraan == C)) {
            if (Prec == Nil) LR.firstRelasi = Next;
            else Prec->next = Next;
            dealokasiRelasi(R);
        } else {
            Prec = R;
        }
        R = Next;
    }
}

void deleteParent(ListParent &LP, ListRelasi &LR, string idPeserta) {
    if (LP.firstParent == Nil) {
        cout << "List peserta masih kosong." << endl;
        return;
    }
    adrParent P = LP.firstParent, Prec = Nil;
    while (P != Nil && P->info.idPeserta != idPeserta) {
        Prec = P;
        P = P->next;
    }
    if (P == Nil) {
        cout << "Data peserta dengan ID " << idPeserta << " tidak ditemukan." << endl;
        return;
    }
    deleteRelasiByEntity(LR, P, Nil);
    if (Prec == Nil) LP.firstParent = P->next;
    else Prec->next = P->next;
    dealokasiParent(P);
    cout << "Data peserta beserta relasinya berhasil dihapus." << endl;
}

void deleteChild(ListChild &LC, ListRelasi &LR, string idKejuaraan) {
    if (LC.firstChild == Nil) {
        cout << "List kejuaraan masih kosong." << endl;
        return;
    }
    adrChild C = searchChild(LC, idKejuaraan);
    if (C == Nil) {
        cout << "Data kejuaraan dengan ID " << idKejuaraan << " tidak ditemukan." << endl;
        return;
    }
    deleteRelasiByEntity(LR, Nil, C);
    if (C == LC.firstChild && C == LC.lastChild) LC.firstChild = LC.lastChild = Nil;
    else if (C == LC.firstChild) { LC.firstChild = C->next; LC.firstChild->prev = Nil; }
    else if (C == LC.lastChild) { LC.lastChild = C->prev; LC.lastChild->next = Nil; }
    else { C->prev->next = C->next; C->next->prev = C->prev; }
    dealokasiChild(C);
    cout << "Data kejuaraan beserta relasinya berhasil dihapus." << endl;
}

void tambahPeserta(ListParent &LP) {
    string id = inputStr("Masukkan ID Peserta    : ");
    if (searchParent(LP, id) != Nil) {
        cout << "Gagal: ID Peserta sudah terdaftar." << endl;
        return;
    }
    Peserta x{
        id,
        inputStr("Masukkan Nama Peserta  : "),
        inputStr("Masukkan Asal Instansi : "),
        inputInt("Masukkan Usia          : ")
    };
    insertFirstParent(LP, alokasiParent(x));
    cout << "Data peserta berhasil ditambahkan." << endl;
}

void tambahKejuaraan(ListChild &LC) {
    string id = inputStr("Masukkan ID Kejuaraan   : ");
    if (searchChild(LC, id) != Nil) {
        cout << "Gagal: ID Kejuaraan sudah terdaftar." << endl;
        return;
    }
    Kejuaraan x{
        id,
        inputStr("Masukkan Nama Kejuaraan : "),
        inputStr("Masukkan Kategori       : "),
        inputInt("Masukkan Tahun          : ")
    };
    insertLastChild(LC, alokasiChild(x));
    cout << "Data kejuaraan berhasil ditambahkan." << endl;
}

void tambahRelasi(ListParent LP, ListChild LC, ListRelasi &LR) {
    if (LP.firstParent == Nil || LC.firstChild == Nil) {
        cout << "Gagal: Data peserta atau kejuaraan masih kosong." << endl;
        return;
    }
    adrParent P = searchParent(LP, inputStr("Masukkan ID Peserta    : "));
    adrChild C = searchChild(LC, inputStr("Masukkan ID Kejuaraan  : "));
    if (P == Nil || C == Nil) {
        cout << "Gagal: ID Peserta atau ID Kejuaraan tidak ditemukan." << endl;
        return;
    }
    if (searchRelasi(LR, P, C) != Nil) {
        cout << "Gagal: Peserta sudah terdaftar pada kejuaraan tersebut." << endl;
        return;
    }
    insertAfterRelasi(LR, LR.firstRelasi, alokasiRelasi(P, C));
    cout << P->info.namaPeserta << " berhasil didaftarkan ke " << C->info.namaKejuaraan << "." << endl;
}

void showAllPesertaKejuaraan(ListParent LP, ListRelasi LR) {
    if (LP.firstParent == Nil) {
        cout << "Data peserta masih kosong." << endl;
        return;
    }
    int no = 1;
    for (adrParent P = LP.firstParent; P != Nil; P = P->next) {
        cout << no++ << ". "; cetakPeserta(P); cout << endl;
        bool ada = false;
        for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
            if (R->peserta == P) {
                cout << "     - "; cetakKejuaraan(R->kejuaraan); cout << endl;
                ada = true;
            }
        }
        if (!ada) cout << "     (belum mengikuti kejuaraan apa pun)" << endl;
    }
}

void showPesertaByKejuaraan(ListChild LC, ListRelasi LR) {
    if (LC.firstChild == Nil) {
        cout << "Data kejuaraan masih kosong." << endl;
        return;
    }
    adrChild C = searchChild(LC, inputStr("Masukkan ID Kejuaraan : "));
    if (C == Nil) {
        cout << "Kejuaraan tidak ditemukan." << endl;
        return;
    }
    cout << "Kejuaraan: "; cetakKejuaraan(C); cout << endl;
    int no = 0;
    for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
        if (R->kejuaraan == C) {
            cout << "  " << ++no << ". "; cetakPeserta(R->peserta); cout << endl;
        }
    }
    if (no == 0) cout << "  (belum ada peserta yang mengikuti kejuaraan ini)" << endl;
}

void showKejuaraanByPeserta(ListParent LP, ListRelasi LR) {
    if (LP.firstParent == Nil) {
        cout << "Data peserta masih kosong." << endl;
        return;
    }
    adrParent P = searchParent(LP, inputStr("Masukkan ID Peserta : "));
    if (P == Nil) {
        cout << "Peserta tidak ditemukan." << endl;
        return;
    }
    cout << "Peserta: "; cetakPeserta(P); cout << endl;
    int no = 0;
    for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
        if (R->peserta == P) {
            cout << "  " << ++no << ". "; cetakKejuaraan(R->kejuaraan); cout << endl;
        }
    }
    if (no == 0) cout << "  (peserta ini belum mengikuti kejuaraan apa pun)" << endl;
}

void showStatistik(ListParent LP, ListChild LC, ListRelasi LR) {
    cout << "=== Kejuaraan Paling Diminati ===" << endl;
    if (LC.firstChild == Nil) {
        cout << "Data kejuaraan masih kosong." << endl;
    } else {
        int maks = -1;
        for (adrChild C = LC.firstChild; C != Nil; C = C->next) {
            int n = hitungRelasi(LR, Nil, C);
            if (n > maks) maks = n;
        }
        if (maks == 0) {
            cout << "Belum ada peserta yang terdaftar pada kejuaraan mana pun." << endl;
        } else {
            for (adrChild C = LC.firstChild; C != Nil; C = C->next) {
                if (hitungRelasi(LR, Nil, C) == maks) {
                    cetakKejuaraan(C);
                    cout << "\n  Jumlah peserta: " << maks << endl;
                    for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
                        if (R->kejuaraan == C) {
                            cout << "    - " << R->peserta->info.namaPeserta << " (" << R->peserta->info.idPeserta << ")" << endl;
                        }
                    }
                }
            }
        }
    }

    cout << "\n=== Peserta dengan Keikutsertaan Paling Sedikit ===" << endl;
    if (LP.firstParent == Nil) {
        cout << "Data peserta masih kosong." << endl;
    } else {
        int mins = -1;
        for (adrParent P = LP.firstParent; P != Nil; P = P->next) {
            int n = hitungRelasi(LR, P, Nil);
            if (mins == -1 || n < mins) mins = n;
        }
        for (adrParent P = LP.firstParent; P != Nil; P = P->next) {
            if (hitungRelasi(LR, P, Nil) == mins) {
                cetakPeserta(P);
                cout << "\n  Jumlah kejuaraan diikuti: " << mins << endl;
                if (mins == 0) {
                    cout << "    - (belum mengikuti kejuaraan)" << endl;
                } else {
                    for (adrRelasi R = LR.firstRelasi; R != Nil; R = R->next) {
                        if (R->peserta == P) {
                            cout << "    - " << R->kejuaraan->info.namaKejuaraan << " (" << R->kejuaraan->info.idKejuaraan << ")" << endl;
                        }
                    }
                }
            }
        }
    }
}