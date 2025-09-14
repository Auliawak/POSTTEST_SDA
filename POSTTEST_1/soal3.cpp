#include <iostream>
using namespace std;

struct Mahasiswa {
    char nama[50];
    int nim;
    float ipk;
};

int main() {
    Mahasiswa mahasiswa[5];

    cout << "Masukkan 5 data mahasiswa:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "\nMahasiswa " << (i + 1) << ":" << endl;
        cout << "Nama: ";
        cin >> mahasiswa[i].nama;
        cout << "NIM: ";
        cin >> mahasiswa[i].nim;
        cout << "IPK: ";
        cin >> mahasiswa[i].ipk;
    }

    int indexTertinggi = 0;
    for (int i = 1; i < 5; i++) {
        if (mahasiswa[i].ipk > mahasiswa[indexTertinggi].ipk) {
            indexTertinggi = i;
        }
    }

    cout << "\nData semua mahasiswa:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << (i + 1) << ". Nama : " << mahasiswa[i].nama 
             << ", NIM: " << mahasiswa[i].nim 
             << ", IPK: " << mahasiswa[i].ipk << endl;
    }

    cout << "\nMahasiswa dengan IPK tertinggi:" << endl;
    cout << "Nama: " << mahasiswa[indexTertinggi].nama << endl;
    cout << "NIM: " << mahasiswa[indexTertinggi].nim << endl;
    cout << "IPK: " << mahasiswa[indexTertinggi].ipk << endl;
    
    return 0;
}