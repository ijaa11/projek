#include <iostream>
using namespace std;

int Maksimum(const int arr[], int size);
void balik(int arr[], int size);
int main() {
    int n;
    cout << ": ";
    cin >> n;
    int data[n];
    for (int i = 0; i <n;i++) {
        cin >> data[i];
    }
    cout << "Skor tertinggi: " << Maksimum(data, n) << endl;
    balik(data, n);
    cout << "dibalik: ";
    for (int i = 0; i < n; i++) {
        cout << data[i] << " ";
    }
    cout << endl;
    return 0;
}
int Maksimum(const int arr[], int size) {
    int maks = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > maks) {
            maks = arr[i];
        }
    }
    return maks;
}
void balik(int arr[], int size) {
    for (int i = 0; i < size / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = temp;
    }
}