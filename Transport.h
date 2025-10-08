#pragma once
#include <string>
#include <fstream>
using namespace std;

class Transport {
protected:
    string name;
    int speed;
    int capacity;
public:
    Transport(string n = "", int s = 0, int c = 0);

    virtual void input();
    virtual void show() const;
    virtual void save(ofstream& fout) const;

    virtual ~Transport() {}
};
