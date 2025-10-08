#include <iostream>
#include <fstream>
#include "Car.h"
#include "Truck.h"
#include "Ship.h"
#include "Airplane.h"
using namespace std;

int main() {
    Transport** arr = nullptr;
    int size = 0;
    int choice;

    do {
        cout << "\n1. Add transport\n";
        cout << "2. Delete last transport\n";
        cout << "0. Exit\n";

        while (true) {
            try {
                cout << "Your choice: ";
                cin >> choice;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    throw "Must enter a number!";
                }
                if (choice < 0 || choice > 2) throw "Choice must be 0, 1, or 2!";
                break;
            }
            catch (const char* msg) {
                cout << "Error: " << msg << endl;
            }
        }

        switch (choice) {
        case 1: {
            int t;

            while (true) {
                try {
                    cout << "Select transport type:\n";
                    cout << "1. Car\n2. Truck\n3. Ship\n4. Airplane\n";
                    cout << "Your choice: ";
                    cin >> t;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        throw "Must enter a number!";
                    }
                    if (t < 1 || t > 4) throw "Number must be between 1 and 4!";
                    break;
                }
                catch (const char* msg) {
                    cout << "Error: " << msg << endl;
                }
            }

            Transport* newTransport = nullptr;
            if (t == 1) newTransport = new Car();
            else if (t == 2) newTransport = new Truck();
            else if (t == 3) newTransport = new Ship();
            else if (t == 4) newTransport = new Airplane();

            newTransport->input();

            Transport** temp = new Transport * [size + 1];
            for (int i = 0; i < size; i++) temp[i] = arr[i];
            temp[size] = newTransport;
            delete[] arr;
            arr = temp;
            size++;

            ofstream fout("transport.txt", ios::app);
            if (fout.is_open()) {
                newTransport->save(fout);
                fout.close();
            }

            cout << "Added and saved to file!\n";
            break;
        }

        case 2:
            if (size > 0) {
                delete arr[size - 1];
                size--;
                cout << "Last transport deleted!\n";

                ofstream fout("transport.txt");
                for (int i = 0; i < size; i++)
                    arr[i]->save(fout);
                fout.close();
            }
            else {
                cout << "List is empty!\n";
            }
            break;

        case 0:
            cout << "Exiting...\n";
            break;
        }

    } while (choice != 0);

    for (int i = 0; i < size; i++) delete arr[i];
    delete[] arr;
}
