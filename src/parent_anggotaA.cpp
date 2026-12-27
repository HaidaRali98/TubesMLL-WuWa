#include "mll_gacha.h"
void createListBanner(ListBanner &LB) {
    LB.first = NULL;                 // list kosong
}

adrBanner allocateBanner(InfoBanner x) {
    adrBanner P = new ElmBanner;     // minta memori untuk 1 node
    P->info = x;                     // isi data
    P->firstRelasi = NULL;           // banner baru belum punya karakter
    P->next = NULL;
    return P;
}

adrRelasi allocateRelasi(adrKarakter C) {
    adrRelasi R = new ElmRelasi;
    R->toChar = C;                   // simpan ALAMAT karakter (bukan salinan!)
    R->next = NULL;
    return R;
}

// (a) Insert Parents (A)
void insertLastBanner(ListBanner &LB, adrBanner P) {
    if (LB.first == NULL) {          // list kosong -> P jadi elemen pertama
        LB.first = P;
    } else {
        adrBanner Q = LB.first;
        while (Q->next != NULL) {    // jalan sampai elemen terakhir
            Q = Q->next;
        }
        Q->next = P;                 // sambung di belakangnya
    }
}

// (g) FIND PARENT (A)
adrBanner findBanner(ListBanner LB, string idBanner) {
    adrBanner P = LB.first;
    while (P != NULL) {
        if (P->info.idBanner == idBanner) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// (i) FIND RELASI (A)
adrRelasi findRelasi(adrBanner B, adrKarakter C) {
    if (B == NULL) return NULL;
    adrRelasi R = B->firstRelasi;
    while (R != NULL) {
        if (R->toChar == C) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

//  (c) INSERT RELASI (A)
bool insertRelasi(ListBanner &LB, ListKarakter &LK,
                  string idBanner, string idChar) {
    adrBanner B = findBanner(LB, idBanner);
    adrKarakter C = findKarakter(LK, idChar);    // fungsi B
    if (B == NULL || C == NULL) return false;    // salah satu tidak ada
    if (findRelasi(B, C) != NULL) return false;  // sudah berelasi

    adrRelasi R = allocateRelasi(C);
    if (B->firstRelasi == NULL) {
        B->firstRelasi = R;
    } else {
        adrRelasi Q = B->firstRelasi;
        while (Q->next != NULL) Q = Q->next;
        Q->next = R;                              // sambung di akhir list relasi
    }
    return true;
}

//  (d) DELETE PARENT (A)
bool deleteBanner(ListBanner &LB, string idBanner) {
    adrBanner P = LB.first;
    adrBanner prev = NULL;
    while (P != NULL && P->info.idBanner != idBanner) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;                 // tidak ketemu / list kosong

    adrRelasi R = P->firstRelasi;                // 1) bersihkan list relasi
    while (R != NULL) {
        adrRelasi hapus = R;
        R = R->next;                             // geser DULU sebelum delete
        delete hapus;
    }
    P->firstRelasi = NULL;

    if (prev == NULL) {                          // 2) putus dari list banner
        LB.first = P->next;                      //    kasus: hapus elemen pertama
    } else {
        prev->next = P->next;                    //    kasus: tengah / terakhir
    }
    delete P;
    return true;
}

// (j) SHOW ALL PARENT (A)
void showAllBanner(ListBanner LB) {
    if (LB.first == NULL) {
        cout << "(list banner kosong)\n";
        return;
    }
    for (adrBanner P = LB.first; P != NULL; P = P->next) {
        printBanner(P);
    }
}

// (l) SHOW CHILD DARI PARENT TERTENTU (A)
void showKarakterDariBanner(ListBanner LB, string idBanner) {
    adrBanner B = findBanner(LB, idBanner);
    if (B == NULL) {
        cout << "Banner tidak ditemukan.\n";
        return;
    }
    printBanner(B);
    if (B->firstRelasi == NULL) {
        cout << "   (belum ada karakter)\n";
        return;
    }
    for (adrRelasi R = B->firstRelasi; R != NULL; R = R->next) {
        printKarakter(R->toChar);                // toChar = alamat karakter
    }
}

//  (m) SHOW PARENT BESERTA CHILD-NYA (nested loop) (A)
void showBannerBesertaKarakter(ListBanner LB) {
    if (LB.first == NULL) {
        cout << "(list banner kosong)\n";
        return;
    }
    for (adrBanner B = LB.first; B != NULL; B = B->next) {
        printBanner(B);
        if (B->firstRelasi == NULL) {
            cout << "   (belum ada karakter)\n";
        }
        for (adrRelasi R = B->firstRelasi; R != NULL; R = R->next) {
            printKarakter(R->toChar);
        }
        cout << endl;
    }
}

//  (p) COUNT RELASI TIAP PARENT (A)
void countRelasiSetiapBanner(ListBanner LB) {
    if (LB.first == NULL) {
        cout << "(list banner kosong)\n";
        return;
    }
    for (adrBanner B = LB.first; B != NULL; B = B->next) {
        int n = 0;
        for (adrRelasi R = B->firstRelasi; R != NULL; R = R->next) {
            n++;
        }
        cout << B->info.namaBanner << " : " << n << " karakter\n";
    }
}

// (s) EDIT RELASI / GANTI CHILD (A)
bool editRelasi(ListBanner &LB, ListKarakter &LK, string idBanner,
                string idCharLama, string idCharBaru) {
    adrBanner B = findBanner(LB, idBanner);
    adrKarakter lama = findKarakter(LK, idCharLama);
    adrKarakter baru = findKarakter(LK, idCharBaru);
    if (B == NULL || lama == NULL || baru == NULL) return false;

    adrRelasi R = findRelasi(B, lama);
    if (R == NULL) return false;
    if (findRelasi(B, baru) != NULL) return false;
    R->toChar = baru;
    return true;
}
