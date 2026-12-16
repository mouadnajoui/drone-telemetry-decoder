#include <iostream>
#include <cstdint>

using namespace std;

int main() {

    uint8_t pkt[] = {0xAA, 0x01, 0x02, 0x04, 0xD2, 0xD5};
    const uint8_t* p = pkt;
    


    uint8_t start = *p;
    uint8_t id = *(p + 1);
    uint8_t len = *(p + 2);

    if (start == 0xAA){

    cout << "Start = " << +start << " " << "ID = " << +id << " " << "len = " << +len << endl ;
    cout << "Valid Packet" <<endl << "Payload = ";

            for (int i = 3 ;i < 3 + len; ++i ){

                cout << +*(p + i) << " ";

            }
            

    } else {

        cout << "Bad sync byte";

    }
    

 return 0;
}