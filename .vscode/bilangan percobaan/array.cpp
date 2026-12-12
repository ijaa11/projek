#include <iostream>
using namespace std;

int main(){
    int nama[2][3];

    for(int i = 0; i < 2; i++){
        for(int j = 0; j < 3; j++){
            cin >> nama[i][j] ;
        }
    }
     for(int i = 0; i < 2; i++){
        for(int j = 0; j < 3; j++){
            cout << nama[i][j] << " "; 
        }
        cout << endl;
    }

}
