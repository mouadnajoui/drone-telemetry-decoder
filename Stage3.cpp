#include <iostream>
#include <cstdint>

using namespace std;

int main() {

    uint8_t pkt[] = {0xAA, 0x01, 0x02, 0x04, 0xD2, 0xD5};


    // size of the array
    int s = sizeof(pkt);
    cout << "Size of the array is : " << s << endl ;

    // lenght of the array
    int l = sizeof(pkt) / sizeof(pkt[0]) ;


    // print the array
    for (const uint8_t* p = pkt; p < pkt + l; ++p){

        cout << +*p << " ";

    }


 return 0;
}