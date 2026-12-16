#include <iostream>
#include <cstdint>

using namespace std;

bool push(uint8_t* buf, int size, int& head, int& count, uint8_t value)
{
    if (count == size) return false;   // full, refuse
    buf[head] = value;
    head = (head + 1) % size;
    count++;
    return true;
}

bool pop(uint8_t* buf, int size, int& tail, int& count, uint8_t& out)
{
    if (count == 0) return false;      // empty, refuse
    out = buf[tail];
    tail = (tail + 1) % size;
    count--;
    return true;
}


int main() {
    const int SIZE = 8;
    uint8_t buf[SIZE] = {0};
    uint8_t value = 10;
    int count = 0;
    int head = 0;
    int tail = 0;

        for (int i = 1; i <= 3; ++i) {
            push(buf, SIZE, head, count, value);
            value += 10;
        }

                for (int n = 0; n < 4; ++n) {
                    if (pop(buf, SIZE, tail, count, value)) {
                        cout << +value << endl;

                } else {
                        cout << "empty" << endl;
                        
                }
                }

    return 0;
}