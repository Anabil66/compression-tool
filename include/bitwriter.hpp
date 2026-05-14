#pragma once

#include <fstream>
#include <cstdint>
using namespace std;

class bitwriter
{

private:
    ostream &out;

    uint8_t buffer = 0;
    int bitCount = 0;

public:
    bitwriter(ostream &o) : out(o) {} // load output file into ofstream variable out while creating instance of class

    void writeBit(bool bit); // helper function
    void writeBits(uint32_t value, int count);
    void flush();
};

class bitreader
{

private:
    istream &in;

    uint8_t buffer = 0;
    int bitsRemaining = 0;

public:
    bitreader(istream &i) : in(i) {} // load the input file into ifstream variable in while creating instance of class

    bool readBit();
    uint32_t readBits(int count);
};