# Cara pakai:  make        -> compile jadi file "tubes"
#              make clean  -> hapus hasil compile
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g
SRC = src/main.cpp src/parent_anggotaA.cpp src/child_anggotaB.cpp

tubes: $(SRC) src/mll_gacha.h
	$(CXX) $(CXXFLAGS) -o tubes $(SRC)

clean:
	rm -f tubes tubes.exe
