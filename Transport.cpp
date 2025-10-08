#include "Transport.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Transport::Transport(string n, int s, int c) : name(n), speed(s), capacity(c) {}

void Transport::input() {

    while (true) {
        try {
            cout << "Name: ";
            cin.ignore(10000, '\n');
            getline(cin, name);

            bool isNumber = true;
            for (char c : name) if (!isdigit(c)) { isNumber = false; break; }

            if (isNumber || name.empty())
                throw "Invalid name! Must contain letters, not numbers!";

            break;
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
    }

    while (true) {
        try {
            cout << "Speed (km/h): ";
            cin >> speed;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw "Speed must be a number!";
            }

            if (speed <= 0) throw "Speed must be positive!";
            cin.ignore(10000, '\n');
            break;
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
    }


    while (true) {
        try {
            cout << "Capacity (persons): ";
            cin >> capacity;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw "Capacity must be a number!";
            }

            if (capacity <= 0) throw "Capacity must be positive!";
            cin.ignore(10000, '\n');
            break;
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
    }
}


void Transport::show() const {
    cout << "Name: " << name << endl;
    cout << "Speed: " << speed << " km/h" << endl;
    cout << "Capacity: " << capacity << " persons" << endl << endl;
}

void Transport::save(ofstream& fout) const {
    fout << "Name: " << name << endl;
    fout << "Speed: " << speed << " km/h" << endl;
    fout << "Capacity: " << capacity << " persons" << endl << endl;
}
