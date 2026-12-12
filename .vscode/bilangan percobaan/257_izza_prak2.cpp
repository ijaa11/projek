#include <iostream>
using namespace std;

int main() 
{
    long long totalDetik;

    
    cin >> totalDetik;

    long long jam = totalDetik/3600;
    long long sisa = totalDetik% 3600;
    long long menit = sisa/60;
    long long detik = sisa % 60;

    cout << " waktu latihan miyuki " 
         << jam << " jam, "
         << menit << " menit, "
         << detik << " detik" << endl;

    return 0;
}