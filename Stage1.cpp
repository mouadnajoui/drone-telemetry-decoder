#include <iostream>
#include <string>

using namespace std;

int main() {

string line = "ALT:120.5;SPD:35;BAT:87";
int start = 0;

    while (true) {
    size_t end = line.find(';', start);     
    string field = line.substr(start, end - start);   

    size_t colon = field.find(':');                  
    string key   = field.substr(0, colon);         
    double value = stod(field.substr(colon + 1));  

    cout << key << " = " << value << endl;

    if (end == string::npos) break;              
    start = end + 1;              

    }

    return 0;
}