#ifndef KEJUARAAN_H_INCLUDED
#define KEJUARAAN_H_INCLUDED

#include <iostream>
#include <string>

#define Nil NULL

using namespace std;

struct Peserta {
    string idPeserta, namaPeserta, asalInstansi;
    int usia;
};

struct Kejuaraan {
    string idKejuaraan, namaKejuaraan, kategori;
    int tahun;
};

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;
typedef struct ElmRelasi *adrRelasi;

struct ElmParent {
    Peserta info;
    adrParent next;
};

struct ElmChild {
    Kejuaraan info;
    adrChild next, prev;
};

struct ElmRelasi {
    adrParent peserta;
    adrChild kejuaraan;
    adrRelasi next;
};

struct ListParent { adrParent firstParent; };
struct ListChild { adrChild firstChild, lastChild; };
struct ListRelasi { adrRelasi firstRelasi; };

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
void createListRelasi(ListRelasi &LR);

adrParent alokasiParent(Peserta x);
adrChild alokasiChild(Kejuaraan x);
adrRelasi alokasiRelasi(adrParent P, adrChild C);

void dealokasiParent(adrParent &P);
void dealokasiChild(adrChild &C);
void dealokasiRelasi(adrRelasi &R);

void insertFirstParent(ListParent &LP, adrParent P);
void insertLastChild(ListChild &LC, adrChild C);
void insertAfterRelasi(ListRelasi &LR, adrRelasi Prec, adrRelasi R);

adrParent searchParent(ListParent LP, string idPeserta);
adrChild searchChild(ListChild LC, string idKejuaraan);
adrRelasi searchRelasi(ListRelasi LR, adrParent P, adrChild C);

void deleteRelasiByEntity(ListRelasi &LR, adrParent P, adrChild C);
void deleteParent(ListParent &LP, ListRelasi &LR, string idPeserta);
void deleteChild(ListChild &LC, ListRelasi &LR, string idKejuaraan);

void tambahPeserta(ListParent &LP);
void tambahKejuaraan(ListChild &LC);
void tambahRelasi(ListParent LP, ListChild LC, ListRelasi &LR);

void showAllPesertaKejuaraan(ListParent LP, ListRelasi LR);
void showPesertaByKejuaraan(ListChild LC, ListRelasi LR);
void showKejuaraanByPeserta(ListParent LP, ListRelasi LR);
void showStatistik(ListParent LP, ListChild LC, ListRelasi LR);

#endif