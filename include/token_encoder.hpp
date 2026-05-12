#pragma once

#include <vector>
#include <cstdint>
#include "minheap.hpp"
#include "bitwriter.hpp"
#include <iostream>

enum tokenType
{
    LITERAL,
    MATCH
};

struct Match
{
    uint16_t offset;
    uint16_t length;
};

struct Token
{
    tokenType type;

    union
    {
        unsigned char literal;
        Match match;
    };

    static Token makeLiteral(unsigned char l)
    {
        Token t{};
        t.type = LITERAL;
        t.literal = l;
        return t;
    }

    static Token makeMatch(uint16_t off, uint8_t len)
    {
        Token t{};
        t.type = MATCH;
        t.match.offset = off;
        t.match.length = len;
        return t;
    }
};

struct EncodedValue
{
    int symbol;
    int extraBits;
    int extraBitCount;
};


struct RangeEntry
{
    int min;
    int max;
    int extraBitCount;
    int symbol;
};

inline const std::vector<RangeEntry> lengthTable = {

    {3, 3, 0, 257},
    {4, 4, 0, 258},
    {5, 5, 0, 259},

    {6, 7, 1, 260},

    {8, 11, 2, 261},

    {12, 19, 3, 262},

    {20, 35, 4, 263},

    {36, 67, 5, 264}};

inline const std::vector<RangeEntry> distanceTable = {
    {1, 1, 0, 0},
    {2, 2, 0, 1},
    {3, 3, 0, 2},
    {4, 4, 0, 3},
    {5, 6, 1, 4},
    {7, 8, 1, 5},
    {9, 12, 2, 6},
    {13, 16, 2, 7},
    {17, 24, 3, 8},
    {25, 32, 3, 9},
    {33, 48, 4, 10},
    {49, 64, 4, 11},
    {65, 96, 5, 12},
    {97, 128, 5, 13},
    {129, 192, 6, 14},
    {193, 256, 6, 15},
    {257, 384, 7, 16},
    {385, 512, 7, 17},
    {513, 768, 8, 18},
    {769, 1024, 8, 19},
    {1025, 1536, 9, 20},
    {1537, 2048, 9, 21},
    {2049, 3072, 10, 22},
    {3073, 4096, 10, 23}};

EncodedValue encodeLength(int length);
EncodedValue encodeOffset(int distance);

struct hCode
{
    uint32_t bits;
    uint8_t bitlength;
};

struct hNode
{
    int symbol;
    uint32_t weight;

    hNode *left;
    hNode *right;
};

struct HuffmanTree
{
    hNode *root;

    std::vector<hCode> codes;
};

/* better to create these locally
std::vector<uint32_t> lit_lenFreqTable(265);
std::vector<uint32_t> offsetFreqTable(24);

std::vector<hCode> lit_lenTable(265);
std::vector<hCode> offsetTable(24);
*/

HuffmanTree createHuffman(std::vector<uint32_t> &freqTable);

void writeTree(bitwriter &writer, hNode *root, int symbolBitCount);
/*
writeTree(writer, litLenTree, 9);

writeTree(writer, offsetTree, 5);
*/

hNode *readTree(bitreader &reader, int bitCount);
/*same values of bitcount*/

void writeEncodedValue(bitwriter &writer, EncodedValue ev, std::vector<hCode> &table);

void deleteTree(hNode *&root);

int decodeTree(bitreader &reader, hNode *root);

int decodeLength(bitreader &reader, int symbol);

int decodeOffset(bitreader &reader, int symbol);

