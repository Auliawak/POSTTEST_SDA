#include <iostream>
using namespace std;

int main() {
    int matriks[3][3];

    cout << "Masukkan elemen matriks 3x3:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << "Elemen [" << i << "][" << j << "]: ";
            cin >> matriks[i][j];
        }
    }

    cout << "\nMatriks yang dimasukkan:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << matriks[i][j] << " ";
        }
        cout << endl;
    }

    int diagonalUtama = 0;
    for (int i = 0; i < 3; i++) {
        diagonalUtama += matriks[i][i];
    }

    int diagonalSekunder = 0;
    for (int i = 0; i < 3; i++) {
        diagonalSekunder += matriks[i][2-i];
    }

    cout << "\nDiagonal utama: " << matriks[0][0] << " + " << matriks[1][1] << " + " << matriks[2][2] << " = " << diagonalUtama << endl;
    cout << "Diagonal sekunder: " << matriks[0][2] << " + " << matriks[1][1] << " + " << matriks[2][0] << " = " << diagonalSekunder << endl;
    cout << "Jumlah diagonal utama + diagonal sekunder = " << diagonalUtama + diagonalSekunder << endl;
    
    return 0;
}