#include <iostream>
using namespace std;

void tukarnilai(int **a, int **b) {
    int nilai = **a;
    **a = **b;
    **b = nilai;
}
int main() {
    int nilai1, nilai2;
    
    cout << "Masukkan nilai pertama: ";
    cin >> nilai1;
    cout << "Masukkan nilai kedua: ";
    cin >> nilai2;
    
    cout << "\nSebelum pertukaran:" << endl;
    cout << "Nilai 1: " << nilai1 << endl;
    cout << "Nilai 2: " << nilai2 << endl;

    int *ptr1 = &nilai1;
    int *ptr2 = &nilai2;

    tukarnilai(&ptr1, &ptr2);
    
    cout << "\nSetelah pertukaran:" << endl;
    cout << "Nilai 1: " << nilai1 << endl;
    cout << "Nilai 2: " << nilai2 << endl;
    
    return 0;
}