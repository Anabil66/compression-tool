#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

const int SEARCH_BUFFER = 4096;
const int LOOKAHEAD_BUFFER = 64;
const int WINDOW_SIZE = SEARCH_BUFFER + LOOKAHEAD_BUFFER;
const int MIN_MATCH = 3;

const int HASH_SIZE = 1 << 16;
const int WINDOW_MASK = SEARCH_BUFFER - 1;

enum tokenType {
    LITERAL,
    MATCH
};

struct Match {
    uint16_t offset;
    uint16_t length;
};

struct Token {
    tokenType type;

    union {
        unsigned char literal;
        Match match; 
        
    };

    static Token makeLiteral(unsigned char l) {
        Token t{};
        t.type = LITERAL;
        t.literal = l;
        return t;
    }

    static Token makeMatch(uint16_t off, uint8_t len) {
        Token t{};
        t.type = MATCH;
        t.match.offset = off;
        t.match.length = len;
        return t;
    }
};

class bitwriter{

private :
    ofstream &out;

    uint8_t buffer = 0;
    int bitCount = 0;

public :
    bitwriter(ofstream &o) : out(o){}       //load output file into ofstream variable out while creating instance of class

    void writeBit(bool bit);                //helper function
    void writeBits(uint32_t value, int count);
    void flush();

};

class bitreader{

private:
    ifstream &in;

    uint8_t buffer = 0;
    int bitsRemaining = 0;

public:
    bitreader(ifstream &i) : in(i){}    // load the input file into ifstream variable in while creating instance of class

    bool readBit();
    uint32_t readBits(int count);
};



Match findBestMatch(vector<unsigned char>& buffer, int currentPos, vector<int>& head, vector<int>& prev, uint64_t bytesRead);

vector<Token> generateTokens(vector<unsigned char> &data);

vector<unsigned char> decompressTokens(const vector<Token> &tokens);

void lz(string sourceFile, string destinationFile);

void unlz(string sourceFile, string destinationFile);