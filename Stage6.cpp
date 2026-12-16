#include <iostream>
#include <cstdint>
using namespace std;

int main() {
    uint8_t status = 0b00000101;
    const uint8_t FLAG_ARMED = 1 << 0;
    const uint8_t FLAG_GPS   = 1 << 1;
    const uint8_t FLAG_BAT   = 1 << 2;

    if (status & FLAG_ARMED) {
        cout << "bit 0: SET" << endl;
        status |= FLAG_GPS;
        cout << "after setting bit 1: " << +status << endl;
        status &= ~FLAG_BAT;
        cout << "Reset = " << +status << endl;
    } else {
        cout << "bit 0: clear" << endl;
    }

uint8_t hi = 0x04;
uint8_t lo = 0xD2;
uint16_t value = (hi << 8) | lo;

    cout << value << endl;



    return 0;
}