// child_anggotaB.cpp  -  BAGIAN ANGGOTA B (List Karakter / Child)
#include "mll_gacha.h"
// PRIMITIF DASAR
void createListKarakter(ListKarakter &LK) {
    LK.first = NULL;                 // list kosong
}

adrKarakter allocateKarakter(InfoKarakter x) {
    adrKarakter C = new ElmKarakter; // minta memori 1 node
    C->info = x;                     // isi data
    C->next = NULL;                  // belum nyambung ke siapa-siapa
    return C;
}
// (b) INSERT CHILD , PROGRESS 1
void insertLastKarakter(ListKarakter &LK, adrKarakter C) {
    if (LK.first == NULL) {
        LK.first = C;
    } else {
        adrKarakter Q = LK.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}
// (h) FIND CHILD , PROGRESS 1
adrKarakter findKarakter(ListKarakter LK, string idChar) {
    adrKarakter C = LK.first;
    while (C != NULL) {
        if (C->info.idChar == idChar) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}
// PEMBANTU untuk (e) dan (f) , PROGRESS 1
bool hapusRelasiDiBanner(adrBanner B, adrKarakter C) {
    if (B == NULL || C == NULL) {
        return false;
    }
    adrRelasi R = B->firstRelasi;
    adrRelasi prev = NULL;
    while (R != NULL && R->toChar != C) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) {
        return false;
    }
    if (prev == NULL) {
        B->firstRelasi = R->next;
    } else {
        prev->next = R->next;
    }
    delete R;
    return true;
}
// (f) DELETE RELASI , PROGRESS 1
bool deleteRelasi(ListBanner &LB, string idBanner, string idChar) {
    adrBanner B = findBanner(LB, idBanner);
    if (B == NULL) {
        return false;
    }
    for (adrRelasi R = B->firstRelasi; R != NULL; R = R->next) {
        if (R->toChar->info.idChar == idChar) {
            return hapusRelasiDiBanner(B, R->toChar);
        }
    }
    return false;
}
// (e) DELETE CHILD  , PROGRESS 1
bool deleteKarakter(ListBanner &LB, ListKarakter &LK, string idChar) {
    adrKarakter C = LK.first;
    adrKarakter prev = NULL;
    while (C != NULL && C->info.idChar != idChar) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        return false;
    }

    // Hapus semua relasi yang menunjuk ke C di seluruh banner terlebih dahulu
    for (adrBanner B = LB.first; B != NULL; B = B->next) {
        hapusRelasiDiBanner(B, C);
    }

    // Putus C dari List Karakter
    if (prev == NULL) {
        LK.first = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    return true;
}

// (k) SHOW ALL CHILD , PROGRESS 2
void showAllKarakter(ListKarakter LK) {
    if (LK.first == NULL) {
        cout << "(list karakter kosong)\n";
        return;
    }
    for (adrKarakter C = LK.first; C != NULL; C = C->next) {
        printKarakter(C);
    }
}
// (n) SHOW CHILD BESERTA PARENT-NYA , PROGRESS 2
void showKarakterBesertaBanner(ListBanner LB, ListKarakter LK) {
    if (LK.first == NULL) {
        cout << "(list karakter kosong)\n";
        return;
    }
    for (adrKarakter C = LK.first; C != NULL; C = C->next) {
        printKarakter(C);
        bool ada = false;
        for (adrBanner B = LB.first; B != NULL; B = B->next) {
            if (findRelasi(B, C) != NULL) {
                cout << "      -> muncul di banner: " << B->info.namaBanner << endl;
                ada = true;
            }
        }
        if (!ada) {
            cout << "      -> belum muncul di banner manapun\n";
        }
        cout << endl;
    }
}
// (o) SHOW PARENT DARI CHILD TERTENTU , PROGRESS 2
void showBannerDariKarakter(ListBanner LB, ListKarakter LK, string idChar) {
    adrKarakter C = findKarakter(LK, idChar);
    if (C == NULL) {
        cout << "Karakter tidak ditemukan.\n";
        return;
    }
    cout << "Karakter " << C->info.namaChar << " ada di banner:\n";
    bool ada = false;
    for (adrBanner B = LB.first; B != NULL; B = B->next) {
        if (findRelasi(B, C) != NULL) {
            printBanner(B);
            ada = true;
        }
    }
    if (!ada) {
        cout << "   (tidak ada)\n";
    }
}
// (q) COUNT RELASI MILIK CHILD TERTENTU , POGRESS 3
int countRelasiKarakter(ListBanner LB, ListKarakter LK, string idChar) {
    adrKarakter C = findKarakter(LK, idChar);
    if (C == NULL) {
        return -1;
    }
    int n = 0;
    for (adrBanner B = LB.first; B != NULL; B = B->next) {
        if (findRelasi(B, C) != NULL) {
            n++;
        }
    }
    return n;
}
// (r) COUNT CHILD TANPA RELASI , PROGRESS 3
int countKarakterTanpaRelasi(ListBanner LB, ListKarakter LK) {
    int count = 0;
    for (adrKarakter C = LK.first; C != NULL; C = C->next) {
        bool ketemu = false;
        for (adrBanner B = LB.first; B != NULL && !ketemu; B = B->next) {
            if (findRelasi(B, C) != NULL) {
                ketemu = true;
            }
        }
        if (!ketemu) {
            count++;
        }
    }
    return count;
}
