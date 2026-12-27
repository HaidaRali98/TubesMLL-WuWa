#!/bin/bash
# Mac / Linux / Git Bash: jalankan  ./build.sh
g++ -Wall -Wextra -std=c++11 -g -o tubes src/main.cpp src/parent_anggotaA.cpp src/child_anggotaB.cpp \
  && echo "Compile BERHASIL -> jalankan: ./tubes" \
  || echo "Compile GAGAL, baca pesan error di atas."
