#ifndef MLL_GACHA_H
#define MLL_GACHA_H

#include <iostream>
#include <string>
using namespace std;
// CHILD : Karakter (Resonator)  -> berdiri sendiri, TIDAK tahu siapa parent-nya
struct InfoKarakter {
    string idChar;     // contoh: "C01"
    string namaChar;   // contoh: "Camellya"
    string elemen;     // Aero / Havoc / Fusion / Glacio / Electro / Spectro
    int rarity;        // 4 atau 5 (bintang)
    int baseATK;       // nilai serangan dasar
};
typedef struct ElmKarakter *adrKarakter;
struct ElmKarakter {
    InfoKarakter info;
    adrKarakter next;
};
struct ListKarakter {
    adrKarakter first;
};
// RELASI : node perantara yang menempel di Banner.
//          Isinya cuma "alamat karakter" dan "relasi berikutnya".
typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    adrKarakter toChar;   // menunjuk ke node karakter di ListKarakter
    adrRelasi next;       // relasi berikutnya di banner yang SAMA
};
// PARENT : Banner
struct InfoBanner {
    string idBanner;      // contoh: "B01"
    string namaBanner;    // contoh: "End-of-Lost-Trail"
    string tipeBanner;    // Limited / Rerun
    int durasiHari;       // lama banner (hari)
    int hardPity;         // batas pull 5-star dijamin (80)
};
typedef struct ElmBanner *adrBanner;
struct ElmBanner {
    InfoBanner info;
    adrRelasi firstRelasi;  // kepala list relasi milik banner ini
    adrBanner next;
};
struct ListBanner {
    adrBanner first;
};

// DAFTAR FUNGSI  (PIC = penanggung jawab)

//  Primitif dasar
void createListBanner(ListBanner &LB);              // A
adrBanner allocateBanner(InfoBanner x);             // A
adrRelasi allocateRelasi(adrKarakter C);            // A
void createListKarakter(ListKarakter &LK);          // B (sudah jadi sbg contoh)
adrKarakter allocateKarakter(InfoKarakter x);       // B (sudah jadi sbg contoh)

//  INSERT
void insertLastBanner(ListBanner &LB, adrBanner P);                      // (a) A
void insertLastKarakter(ListKarakter &LK, adrKarakter C);                // (b) B
bool insertRelasi(ListBanner &LB, ListKarakter &LK,
                  string idBanner, string idChar);                       // (c) A

//  DELETE
bool deleteBanner(ListBanner &LB, string idBanner);                      // (d) A
bool deleteKarakter(ListBanner &LB, ListKarakter &LK, string idChar);    // (e) B
bool deleteRelasi(ListBanner &LB, string idBanner, string idChar);       // (f) B
bool hapusRelasiDiBanner(adrBanner B, adrKarakter C);                    // pembantu (e)(f) B

//  FIND
adrBanner findBanner(ListBanner LB, string idBanner);                    // (g) A
adrKarakter findKarakter(ListKarakter LK, string idChar);                // (h) B
adrRelasi findRelasi(adrBanner B, adrKarakter C);                        // (i) A

//  SHOW
void showAllBanner(ListBanner LB);                                       // (j) A
void showAllKarakter(ListKarakter LK);                                   // (k) B
void showKarakterDariBanner(ListBanner LB, string idBanner);             // (l) A
void showBannerBesertaKarakter(ListBanner LB);                           // (m) A
void showKarakterBesertaBanner(ListBanner LB, ListKarakter LK);          // (n) B  (10 poin)
void showBannerDariKarakter(ListBanner LB, ListKarakter LK,
                            string idChar);                              // (o) B

//  COUNT
void countRelasiSetiapBanner(ListBanner LB);                             // (p) A
int  countRelasiKarakter(ListBanner LB, ListKarakter LK, string idChar); // (q) B
int  countKarakterTanpaRelasi(ListBanner LB, ListKarakter LK);           // (r) B

//  EDIT
bool editRelasi(ListBanner &LB, ListKarakter &LK, string idBanner,
                string idCharLama, string idCharBaru);                   // (s) A
// FUNGSI CETAK BERSAMA (dipakai A dan B, sudah jadi, tinggal dipanggil)
inline void printKarakter(adrKarakter C) {
    cout << "   - [" << C->info.idChar << "] " << C->info.namaChar
         << " | " << C->info.elemen
         << " | Rarity " << C->info.rarity
         << " | ATK " << C->info.baseATK << endl;
}
inline void printBanner(adrBanner B) {
    cout << "[" << B->info.idBanner << "] " << B->info.namaBanner
         << " | " << B->info.tipeBanner
         << " | " << B->info.durasiHari << " hari"
         << " | Hard Pity " << B->info.hardPity << endl;
}

#endif
// mll_gacha.h FILE BERSAMA (header ADT)
// Kasus : Pengolahan Data Banner Convene & Pool Resonator Wuthering Waves
// MLL   : Tipe A  (Parent = Banner, Child = Karakter/Resonator,
//                  List Relasi menempel di setiap Banner)
//
//    JANGAN ubah File ini Sendirian , ngomong dlu ke gw
//    Kalau perlu ubah struct / prototype, kabari partner dulu supaya
//    kode kalian berdua tidak jadi tidak cocok.
//
// PEMBAGIAN FILE:
//   parent_anggotaA.cpp , dikerjakan Anggota A udah
//   child_anggotaB.cpp  , dikerjakan Anggota B (KERANGKA, isi TODO)
//   main.cpp            , menu + data dummy udah
