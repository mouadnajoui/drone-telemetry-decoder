#include <iostream>
#include <cstdint>

using namespace std;

bool readHeader(const uint8_t* pkt, int bufLen, uint8_t& id, uint8_t& payloadLen) {
                if (bufLen < 4) return false;
                if (bufLen < 4 + pkt[2]) return false;
                if (pkt[0] != 0xAA) return false;
                id = pkt[1];
                payloadLen = pkt[2];

    return true;
}

int main() {


uint8_t pkt[] = {0xAA, 0x01, 0x02, 0x04, 0xD2, 0xD5};

uint8_t id, len;

uint8_t sum = 0;


int l = sizeof(pkt)/sizeof(pkt[0]);

        if (readHeader(pkt, l, id, len)) {

            cout << "Start = " << +*pkt << " " << "ID = " << +id << " " << "Len = " << +len << endl ;
            cout << "Valid Packet" <<endl << "Payload = ";

            for (int i = 3 ;i < 3 + len; ++i ){

                cout << +*(pkt + i) << " ";
            }
            
                for(int n = 1; n < 3 + len; ++n){

                    sum ^= pkt[n];
                    
            } cout << endl << "Computed = " << +sum;
                
            uint8_t received = pkt[3 + len];

                if (sum == received) {
                    cout << endl << "Checksum OK";
                } else {
                    cout << endl << "Checksum FAIL";
                }

        } else {
            cout << "Bad packet";
        }

 return 0;
}