# Tubes Struktur Data - MLL Tipe A: Banner Convene & Resonator (Wuthering Waves)

Proyek C++ untuk Tugas Besar Struktur Data (Multi Linked List Tipe A).
Dikerjakan berdua: **Anggota A** (List Banner / Parent) dan **Anggota B** (List Karakter / Child).

## Isi paket

```
tubes_mll_wuwa/
├── README.md                  <- file ini (gambaran umum)
├── BRIEF_ANGGOTA_B.md         <- PANDUAN LENGKAP untuk Anggota B (baca ini dulu!)
├── BRIEF_ANGGOTA_A.md         <- ringkasan bagian Anggota A
├── Makefile / build.sh / build.bat   <- cara compile (pilih sesuai laptop)
├── src/
│   ├── mll_gacha.h            <- tipe data + daftar semua fungsi (FILE BERSAMA, jangan diubah sendirian)
│   ├── parent_anggotaA.cpp    <- bagian A (SUDAH JADI)
│   ├── child_anggotaB.cpp     <- bagian B (KERANGKA + TODO)  <- satu-satunya file yg B edit
│   └── main.cpp               <- menu + data dummy (SUDAH JADI)
├── tes/
│   ├── input_semua_fitur.txt        <- skenario tes otomatis (menekan semua menu)
│   ├── hasil_yang_diharapkan.txt    <- output yang benar
│   └── jalankan_tes.sh              <- skrip pembanding (Mac/Linux/Git Bash)
└── referensi_jawaban_B/
    └── child_anggotaB.cpp     <- kunci jawaban bagian B (buka kalau benar-benar buntu)
```

## Cara compile dan jalan

Butuh compiler C++ (`g++`). Pilih salah satu cara:

| Laptop | Perintah |
|---|---|
| Windows | Klik dua kali `build.bat` (butuh MinGW/MSYS2 atau Code::Blocks yang punya g++). Lalu jalankan `tubes.exe` |
| Mac / Linux | `./build.sh` lalu `./tubes` (atau `make` lalu `./tubes`) |
| VS Code | Buka folder proyek, di terminal ketik perintah sesuai laptop di atas |

Manual (semua OS):

```
g++ -Wall -Wextra -std=c++11 -g -o tubes src/main.cpp src/parent_anggotaA.cpp src/child_anggotaB.cpp
```

Kalau memakai IDE (Code::Blocks / Dev-C++ / Visual Studio): buat project baru, tambahkan **ketiga file .cpp** di folder `src` dan pastikan `mll_gacha.h` satu folder dengan mereka.

## Cara tes otomatis

1. Compile dulu sampai berhasil.
2. Mac/Linux/Git Bash: `./tes/jalankan_tes.sh`
   - `PASS` = output programmu sama persis dengan yang diharapkan.
   - `BELUM SAMA` = muncul daftar baris yang beda (tanda `-` diharapkan, `+` punyamu).
3. Windows tanpa Git Bash:
   ```
   tubes.exe < tes\input_semua_fitur.txt > tes\hasil_kamu.txt
   ```
   lalu bandingkan `tes\hasil_kamu.txt` dengan `tes\hasil_yang_diharapkan.txt` di VS Code
   (klik kanan salah satu file, "Select for Compare", lalu klik kanan file satunya, "Compare with Selected").

## Aturan kerja berdua (supaya kode tidak bentrok)

1. A hanya mengedit `parent_anggotaA.cpp`. B hanya mengedit `child_anggotaB.cpp`.
2. `mll_gacha.h` dan `main.cpp` **tidak diubah** tanpa kabar. Kalau perlu, bicarakan dulu.
3. B mengirim ke A hanya **satu file**: `child_anggotaB.cpp`. A tinggal menimpa file itu lalu compile.
4. Sebelum mengirim: pastikan compile tanpa error dan tes yang relevan sudah dijalankan.
5. Dua file .cpp saling memanggil fungsi satu sama lain (misalnya `insertRelasi` milik A memakai `findKarakter` milik B). Itu normal dan sudah diatur lewat `mll_gacha.h`.

## Jadwal (menurut brief dosen, cek ulang tanggalnya di LMS)

| Tahap | Target kode | Fungsi A | Fungsi B |
|---|---|---|---|
| Progress 1 | 40% | a, c, d, g | b, e, f, h |
| Progress 2 | 80% | i, j, l, m | k, n, o |
| Progress 3 | 100% | p, s | q, r |
| Presentasi | demo 15 menit + tanya jawab 30 menit | | |
