#include <iostream>
#include <string>

using namespace std;

int main() {  

    string line = "ALT:120.5;SPD:35;BAT:80"; // example telemetry data with missing battery value
    size_t start = 0; // variable to track the start of each field
    double alt; int spd; int bat; // variables to hold the parsed values
    bool foundAlt = false, foundSpd = false, foundBat = false; // flags to track if each field was found


    // loop to parse each field in the telemetry data
    while (true) {

        size_t end = line.find(';', start);          // where this field ends
        string field = line.substr(start, end - start); // cut from start to end

        size_t colonPos = field.find(':');           // find ':'


        if (colonPos != string::npos) {
        
            string key = field.substr(0, colonPos);  // get key
        
            string value = field.substr(colonPos + 1); // get value

            if (value.empty()) {
                cout << "Value for key '" << key << "' is missing." << endl; // handle missing value
            } else if (key == "ALT") {
                foundAlt = true;
                alt = stod(value); // convert to double
            } else if (key == "SPD") {
                foundSpd = true;
                spd = stoi(value); // convert to int
            } else if (key == "BAT") {
                foundBat = true;
                bat = stoi(value); // convert to int
            }   // end of the if / else if chain

        }   // end of if (colonPos != string::npos)

        if (end == string::npos) break;              // no more ';' means last field
        start = end + 1;                             // move start just after the ';'

    }   // end of while loop

    bool foundAll = foundAlt && foundSpd && foundBat; // flags to track if each field was found


    // Print the results
    if (foundAll) {
        cout << "ALT: " << alt * 3.281 << " ft" << endl;
        cout << "SPD: " << spd / 3.6 << " m/s" << endl;
        if (bat < 0 || bat > 100) {
            cout << "Battery percentage is invalid: " << bat << "%" << endl;
        } else if (bat < 20) {
            cout << "Battery is low: " << bat << "%" << endl;
        } else {
            cout << "BAT: " << bat << "%" << endl;
        }

    } else {
        cout << "Error: Missing required fields." << endl;
    }   // end of if (foundAll)



    return 0;
}