#include <iostream>
using namespace std;
 
int main()
{
  cout << "##  Program C++ Kalkulator Sederhana  ##" << endl;
  cout << "========================================" << endl;
  cout << endl;
 
  int pilihan;
  float variab1, variab2;
 
  cout << "1. Penjumlahan"<< endl;
  cout << "2. Pengurangan"<< endl;
  cout << "3. Perkalian"  << endl;
  cout << "4. Pembagian"  << endl;
  cout << "5. Modulus"    << endl;
  cout << endl;
 
  cout << "Input pilihan operasi: ";
  cin >> pilihan;
  cout << "Angka pertama: ";
  cin >> variab1;
  cout << "Angka kedua: ";
  cin >> variab2;
  cout << endl;
 
  switch (pilihan) {
   case 1:
     cout << "Hasil dari " << variab1 << " + " << variab2 << " = " << variab1+variab2;
     break;
   case 2:
     cout << "Hasil dari " << variab1 << " - " << variab2 << " = " << variab1-variab2;
     break;
   case 3:
     cout << "Hasil dari " << variab1 << " * " << variab2 << " = " << variab1*variab2;
     break;
   case 4:
     cout << "Hasil dari " << variab1 << " / " << variab2 << " = " << variab1/variab2;
     break;
   case 5:
     cout << "Hasil dari " << variab1 << " % " << variab2 << " = " << 
             (int)variab1 % (int)variab2;
     break;
   default :
     printf("Maaf, pilihan menu tidak tersedia");
  }
 
  cout << endl;
  return 0;
}