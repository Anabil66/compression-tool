#include <iostream>
#include <filesystem>
#include "lempel_ziv.hpp"
#include "token_encoder.hpp"
using namespace std;

int max(int a, int b)
{
    return a > b ? a : b;
}

int hashFunc(unsigned char a, unsigned char b, unsigned char c)
{
    return ((a * 257u + b) * 257u + c) & (HASH_SIZE - 1);
}

void insertHash(vector<unsigned char> &data, int pos, vector<int> &head, vector<int> &prev)
{

    int h = hashFunc(data[pos % WINDOW_SIZE], data[(pos + 1) % WINDOW_SIZE], data[(pos + 2) % WINDOW_SIZE]);

    prev[pos % WINDOW_SIZE] = head[h];

    head[h] = pos;
}

Match findBestMatch(vector<unsigned char> &buffer, int currentPos, vector<int> &head, vector<int> &prev, uint64_t bytesRead)
{
    Match best;
    best.offset = 0;
    best.length = 0;

    if (currentPos + 2 >= bytesRead)
        return best;

    int h = hashFunc(buffer[currentPos % WINDOW_SIZE], buffer[(currentPos + 1) % WINDOW_SIZE], buffer[(currentPos + 2) % WINDOW_SIZE]);

    int candidate = head[h];

    int attempts = 0;
    const int MAX_CHAIN = 64;

    while (candidate != -1 &&
           attempts < MAX_CHAIN)
    {

        if (candidate >= currentPos)
            break;

        if (currentPos - candidate > SEARCH_BUFFER)
            break;

        int length = 0;

        while (length < LOOKAHEAD_BUFFER &&
               currentPos + length < bytesRead &&
               // candidate + length < currentPos &&      prevents overlapping mathces. allowed for this version.
               buffer[(candidate + length) % WINDOW_SIZE] ==
                   buffer[(currentPos + length) % WINDOW_SIZE])
        {
            length++;
        }

        if (length > best.length)
        {
            best.length = length;
            best.offset = currentPos - candidate;
        }

        candidate = prev[candidate % WINDOW_SIZE];

        attempts++;
    }

    return best;
}

void compressBlock(vector<Token> &tokens, bitwriter &writer)
{
    try
    {

        vector<uint32_t> lit_lenfreqTable(266, 0);
        vector<uint32_t> offsetFreqTable(24, 0);

        for (const auto &t : tokens)
        {
            if (t.type == LITERAL)
            {
                lit_lenfreqTable[t.literal]++;
            }
            else
            {
                EncodedValue len = encodeLength(t.match.length);

                EncodedValue off = encodeOffset(t.match.offset);

                lit_lenfreqTable[len.symbol]++;
                offsetFreqTable[off.symbol]++;
            }
        }
        lit_lenfreqTable[256] = 1;

        // create huffman trees

        HuffmanTree litLenTree = createHuffman(lit_lenfreqTable);
        HuffmanTree offsetTree = createHuffman(offsetFreqTable);

        // write trees

        writeTree(writer, litLenTree.root, 9);
        writeTree(writer, offsetTree.root, 5);

        for (const auto &t : tokens)
        {

            if (t.type == LITERAL)
            {
                EncodedValue ev;

                ev.symbol = t.literal;
                ev.extraBits = 0;
                ev.extraBitCount = 0;

                writeEncodedValue(writer, ev, litLenTree.codes);
            }
            else
            {
                EncodedValue len = encodeLength(t.match.length);

                EncodedValue off = encodeOffset(t.match.offset);

                writeEncodedValue(writer, len, litLenTree.codes);
                writeEncodedValue(writer, off, offsetTree.codes);
            }
        }
        EncodedValue EOB;
        EOB.symbol = 256;
        EOB.extraBits = 0;
        EOB.extraBitCount = 0;

        writeEncodedValue(writer, EOB, litLenTree.codes);

        deleteTree(litLenTree.root);
        deleteTree(offsetTree.root);
    }

    catch (const std::exception &e)
    {
        cout << "compression block exception " << e.what() << endl;
    }
}

void lz(std::string sourceFile, std::string destinationFile)
{
    std::ifstream src(sourceFile, std::ios::binary);
    if (!src)
    {
        std::cout << "Error: can't load file" << endl;
        return;
    }

    std::ofstream dest(destinationFile, std::ios::binary);
    if (!dest)
    {
        std::cout << "Error: couldn't create file" << endl;
        return;
    }

    bitwriter writer(dest);

    std::vector<int> head(HASH_SIZE, -1);
    std::vector<int> prev(WINDOW_SIZE, -1);

    std::vector<unsigned char> buffer(WINDOW_SIZE, 0);

    uint64_t originalSize = std::filesystem::file_size(sourceFile);
    dest.write((char *)&originalSize, sizeof(originalSize));

    uint64_t bytesLoaded = 0;
    uint64_t pos = 0;

    unsigned char byte;

    while (bytesLoaded < LOOKAHEAD_BUFFER &&
           src.read((char *)&byte, 1))
    {
        buffer[bytesLoaded % WINDOW_SIZE] = byte;
        bytesLoaded++;
    }

    vector<Token> blockTokens;

    while (pos < originalSize)
    {
        if (pos >= bytesLoaded)
        {
            std::cout << "pos exceeded loaded bytes\n";
            break;
        }

        Match match = findBestMatch(buffer, pos, head, prev, bytesLoaded);

        if (match.length >= MIN_MATCH)
        {

            Token t;

            t.type = MATCH;
            t.match = match;

            blockTokens.push_back(t);

            for (int i = 0; i < match.length; i++)
            {
                insertHash(buffer, pos + i, head, prev);
            }

            pos += match.length;

            // refill lookahead
            while (bytesLoaded < pos + LOOKAHEAD_BUFFER &&
                   bytesLoaded < originalSize &&
                   src.read((char *)&byte, 1))
            {
                buffer[bytesLoaded % WINDOW_SIZE] = byte;
                bytesLoaded++;
            }
        }
        else
        {
            Token t;
            t.type = LITERAL;
            t.literal = buffer[pos % WINDOW_SIZE];
            blockTokens.push_back(t);

            insertHash(buffer, pos, head, prev);

            pos++;

            // refill one byte
            if (bytesLoaded < originalSize &&
                src.read((char *)&byte, 1))
            {
                buffer[bytesLoaded % WINDOW_SIZE] = byte;
                bytesLoaded++;
            }
        }
        if (blockTokens.size() >= BLOCK_SIZE)
        {
            compressBlock(blockTokens, writer);
            blockTokens.clear();
        }
    }
    if (!blockTokens.empty())
    {
        compressBlock(blockTokens, writer);
    }
    writer.flush();
}


void unlz(string sourceFile, string destinationFile)
{
    ifstream src(sourceFile, ios::binary);
    if (!src)
    {
        cout << "Error: couldn't load file" << endl;
        return;
    }

    ofstream dest(destinationFile, ios::binary);
    if (!dest)
    {
        cout << "Error: couldn't create file" << endl;
        return;
    }

    uint64_t originalSize;
    src.read((char *)&originalSize, sizeof(originalSize));

    bitreader reader(src);

    vector<unsigned char> window(WINDOW_SIZE, 0); // decoded bytes
    uint64_t bytesWritten = 0;

    while (bytesWritten < originalSize)
    {
        hNode *litlenTree = readTree(reader, 9);
        hNode *offsetTree = readTree(reader, 5);

        while (true)
        {
            int symbol = decodeTree(reader, litlenTree);
            if (symbol == 256)
            {
                break;
            }

            if (symbol <= 255)
            {
                unsigned char byte = (unsigned char)symbol;
                window[bytesWritten % WINDOW_SIZE] = byte;
                dest.put(byte);
                bytesWritten++;
            }
            else
            {
                int length = decodeLength(reader, symbol);
                int offsetSymbol = decodeTree(reader, offsetTree);
                int offset = decodeOffset(reader, offsetSymbol);

                int start = bytesWritten - offset;
                for (int j = 0; j < length; j++)
                {
                    unsigned char byte = window[(start + j) % WINDOW_SIZE];
                    window[bytesWritten % WINDOW_SIZE] = byte;
                    dest.put(byte);
                    bytesWritten++;
                }
            }
        }

        deleteTree(litlenTree);
        deleteTree(offsetTree);
    }
}