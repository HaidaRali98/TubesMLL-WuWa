#include "mll_gacha.h"
// Data dummy bertema Wuthering Waves (nilai baseATK hanya contoh)
void seedData(ListBanner &LB, ListKarakter &LK) {
    // List Child: Resonator
    insertLastKarakter(LK, allocateKarakter({"C01", "Jiyan",      "Aero",   5, 462}));
    insertLastKarakter(LK, allocateKarakter({"C02", "Camellya",   "Havoc",  5, 450}));
    insertLastKarakter(LK, allocateKarakter({"C03", "Cartethyia", "Aero",   5, 425}));
    insertLastKarakter(LK, allocateKarakter({"C04", "Danjin",     "Havoc",  4, 337}));
    insertLastKarakter(LK, allocateKarakter({"C05", "Yangyang",   "Aero",   4, 337}));
    insertLastKarakter(LK, allocateKarakter({"C06", "Aalto",      "Aero",   4, 337}));
    insertLastKarakter(LK, allocateKarakter({"C07", "Youhu",      "Glacio", 4, 337}));
    insertLastKarakter(LK, allocateKarakter({"C08", "Baizhi",     "Glacio", 4, 337}));
    insertLastKarakter(LK, allocateKarakter({"C09", "Chixia",     "Fusion", 4, 337}));

    //  List Parent: Banner
    insertLastBanner(LB, allocateBanner({"B01", "End-of-Lost-Trail",  "Limited", 21, 80}));
    insertLastBanner(LB, allocateBanner({"B02", "Dance-in-the-Storm", "Rerun",   21, 80}));
    insertLastBanner(LB, allocateBanner({"B03", "Jiyan-Rerun-Baru",   "Rerun",   21, 80}));

    //s Relasi (pool tiap banner)
    insertRelasi(LB, LK, "B01", "C02");  // Camellya (5-star rate-up)
    insertRelasi(LB, LK, "B01", "C04");  // Danjin
    insertRelasi(LB, LK, "B01", "C05");  // Yangyang
    insertRelasi(LB, LK, "B01", "C06");  // Aalto

    insertRelasi(LB, LK, "B02", "C03");  // Cartethyia (5-star rate-up, rerun)
    insertRelasi(LB, LK, "B02", "C05");  // Yangyang -> dipakai 2 banner (M ke N)
    insertRelasi(LB, LK, "B02", "C07");  // Youhu
    insertRelasi(LB, LK, "B02", "C08");  // Baizhi
    // B03 sengaja kosong. C01 (Jiyan) & C09 (Chixia) sengaja belum masuk banner.

    if (LK.first == NULL) {
        cout << "[INFO] Data dummy belum terisi: insertLastKarakter / findKarakter"
                " (Anggota B) belum dikerjakan.\n";
    }
}

void menu() {
    cout << "\n===== MLL TIPE A - WUTHERING WAVES =====\n";
    cout << " 1. (a) Insert banner\n";
    cout << " 2. (b) Insert karakter\n";
    cout << " 3. (c) Insert relasi\n";
    cout << " 4. (d) Delete banner\n";
    cout << " 5. (e) Delete karakter\n";
    cout << " 6. (f) Delete relasi\n";
    cout << " 7. (g) Find banner\n";
    cout << " 8. (h) Find karakter\n";
    cout << " 9. (i) Find relasi\n";
    cout << "10. (j) Show semua banner\n";
    cout << "11. (k) Show semua karakter\n";
    cout << "12. (l) Show karakter dari banner tertentu\n";
    cout << "13. (m) Show semua banner + karakternya\n";
    cout << "14. (n) Show semua karakter + banner-nya\n";
    cout << "15. (o) Show banner dari karakter tertentu\n";
    cout << "16. (p) Count relasi tiap banner\n";
    cout << "17. (q) Count relasi karakter tertentu\n";
    cout << "18. (r) Count karakter tanpa relasi\n";
    cout << "19. (s) Edit relasi (ganti karakter di banner)\n";
    cout << " 0. Keluar\n";
    cout << "Pilih: ";
}

int main() {
    ListBanner LB;
    ListKarakter LK;
    createListBanner(LB);
    createListKarakter(LK);
    seedData(LB, LK);

    int pilih;
    string idB, idC, idC2;
    do {
        menu();
        if (!(cin >> pilih)) {            // input habis (EOF) atau bukan angka
            if (cin.eof()) {              // EOF: hentikan program (aman untuk tes otomatis)
                cout << "\nInput berakhir.\n";
                break;
            }
            cin.clear();                  // bukan angka: bersihkan error, ulangi menu
            cin.ignore(10000, '\n');
            pilih = -1;
            cout << "\nMasukkan angka menu!\n";
            continue;
        }
        cout << endl;
        switch (pilih) {
        case 1: {
            InfoBanner x;
            cout << "ID Banner: ";           cin >> x.idBanner;
            if (findBanner(LB, x.idBanner) != NULL) { cout << "ID sudah dipakai!\n"; break; }
            cout << "Nama (tanpa spasi): ";  cin >> x.namaBanner;
            cout << "Tipe (Limited/Rerun): "; cin >> x.tipeBanner;
            cout << "Durasi (hari): ";       cin >> x.durasiHari;
            cout << "Hard pity: ";           cin >> x.hardPity;
            insertLastBanner(LB, allocateBanner(x));
            cout << "Banner ditambahkan.\n";
            break;
        }
        case 2: {
            InfoKarakter x;
            cout << "ID Karakter: ";         cin >> x.idChar;
            if (findKarakter(LK, x.idChar) != NULL) { cout << "ID sudah dipakai!\n"; break; }
            cout << "Nama (tanpa spasi): ";  cin >> x.namaChar;
            cout << "Elemen: ";              cin >> x.elemen;
            cout << "Rarity (4/5): ";        cin >> x.rarity;
            cout << "Base ATK: ";            cin >> x.baseATK;
            insertLastKarakter(LK, allocateKarakter(x));
            cout << "Karakter ditambahkan.\n";
            break;
        }
        case 3:
            cout << "ID Banner: ";   cin >> idB;
            cout << "ID Karakter: "; cin >> idC;
            cout << (insertRelasi(LB, LK, idB, idC)
                     ? "Relasi berhasil dibuat.\n"
                     : "Gagal (ID tidak ada / sudah berelasi).\n");
            break;
        case 4:
            cout << "ID Banner: "; cin >> idB;
            cout << (deleteBanner(LB, idB) ? "Banner + relasinya dihapus.\n"
                                           : "Banner tidak ditemukan.\n");
            break;
        case 5:
            cout << "ID Karakter: "; cin >> idC;
            cout << (deleteKarakter(LB, LK, idC)
                     ? "Karakter + semua relasinya dihapus.\n"
                     : "Karakter tidak ditemukan.\n");
            break;
        case 6:
            cout << "ID Banner: ";   cin >> idB;
            cout << "ID Karakter: "; cin >> idC;
            cout << (deleteRelasi(LB, idB, idC) ? "Relasi dihapus.\n"
                                                : "Relasi tidak ditemukan.\n");
            break;
        case 7: {
            cout << "ID Banner: "; cin >> idB;
            adrBanner B = findBanner(LB, idB);
            if (B) cout << "Ketemu: " << B->info.namaBanner << " (" << B->info.tipeBanner << ")\n";
            else   cout << "Tidak ditemukan.\n";
            break;
        }
        case 8: {
            cout << "ID Karakter: "; cin >> idC;
            adrKarakter C = findKarakter(LK, idC);
            if (C) cout << "Ketemu: " << C->info.namaChar << " (" << C->info.elemen << ")\n";
            else   cout << "Tidak ditemukan.\n";
            break;
        }
        case 9: {
            cout << "ID Banner: ";   cin >> idB;
            cout << "ID Karakter: "; cin >> idC;
            adrBanner B = findBanner(LB, idB);
            adrKarakter C = findKarakter(LK, idC);
            if (B && C && findRelasi(B, C)) cout << "Relasi ADA.\n";
            else cout << "Relasi TIDAK ada.\n";
            break;
        }
        case 10: showAllBanner(LB); break;
        case 11: showAllKarakter(LK); break;
        case 12:
            cout << "ID Banner: "; cin >> idB;
            showKarakterDariBanner(LB, idB);
            break;
        case 13: showBannerBesertaKarakter(LB); break;
        case 14: showKarakterBesertaBanner(LB, LK); break;
        case 15:
            cout << "ID Karakter: "; cin >> idC;
            showBannerDariKarakter(LB, LK, idC);
            break;
        case 16: countRelasiSetiapBanner(LB); break;
        case 17: {
            cout << "ID Karakter: "; cin >> idC;
            int n = countRelasiKarakter(LB, LK, idC);
            if (n < 0) cout << "Karakter tidak ditemukan.\n";
            else cout << "Muncul di " << n << " banner.\n";
            break;
        }
        case 18:
            cout << "Karakter tanpa relasi: " << countKarakterTanpaRelasi(LB, LK) << endl;
            break;
        case 19:
            cout << "ID Banner: ";        cin >> idB;
            cout << "ID Karakter LAMA: "; cin >> idC;
            cout << "ID Karakter BARU: "; cin >> idC2;
            cout << (editRelasi(LB, LK, idB, idC, idC2) ? "Relasi berhasil diganti.\n"
                     : "Gagal (cek ID / relasi lama tidak ada / baru sudah ada di banner).\n");
            break;
        case 0: cout << "Selesai.\n"; break;
        default: cout << "Menu tidak valid.\n";
        }
    } while (pilih != 0);
    return 0;
}
