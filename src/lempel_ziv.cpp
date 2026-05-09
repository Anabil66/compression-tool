#include <iostream>
#include <filesystem>
#include "lempel_ziv.hpp"
using namespace std;



int max(int a, int b){
    return a>b?a:b;
}

int hashFunc(unsigned char a, unsigned char b, unsigned char c){
    return ((a * 257u + b) * 257u + c) & (HASH_SIZE - 1);
}


void insertHash(vector<unsigned char>& data, int pos, vector<int>& head, vector<int>& prev){
    if(pos + 2 >= data.size())
        return;

    int h = hashFunc(data[pos], data[pos + 1], data[pos + 2]);

    prev[pos & WINDOW_MASK] = head[h];

    head[h] = pos;
}

Match findBestMatch(vector<unsigned char>& buffer, int currentPos, vector<int>& head, vector<int>& prev, uint64_t bytesRead)
{
    Match best;
    best.offset = 0;
    best.length = 0;

    if(currentPos + 2 >= bytesRead)
        return best;

    int h = hashFunc(buffer[currentPos % WINDOW_SIZE], buffer[(currentPos + 1) % WINDOW_SIZE], buffer[(currentPos + 2) % WINDOW_SIZE]);

    int candidate = head[h];

    int attempts = 0;
    const int MAX_CHAIN = 64;

    while(candidate != -1 &&
          attempts < MAX_CHAIN)
    {   

        if(candidate >= currentPos)
        break;

 
        if(currentPos - candidate > SEARCH_BUFFER)
            break;

        int length = 0;

        while(length < LOOKAHEAD_BUFFER &&
            currentPos + length < bytesRead &&
            // candidate + length < currentPos &&      prevents overlapping mathces. allowed for this version.
            buffer[(candidate + length)% WINDOW_SIZE]  ==
            buffer[(currentPos + length)% WINDOW_SIZE] )
        {
            length++;
        }

        if(length > best.length){
            best.length = length;
            best.offset = currentPos - candidate;
        }

        candidate = prev[candidate & WINDOW_MASK];

        attempts++;
    }

    return best;
}
/*
vector<Token> generateTokens(vector<unsigned char>& data){
    vector<Token> tokens;

    vector<int> head(HASH_SIZE, -1);
    vector<int> prev(data.size(), -1);

    int pos = 0;

    while(pos < data.size()){

        Match match = findBestMatch(data, pos, head, prev);

        if(match.length >= MIN_MATCH){

            tokens.push_back(Token::makeMatch(match.offset, match.length)
            );

            // insert all skipped positions
            for(int i = 0; i < match.length; i++){
                insertHash(data, pos, head, prev);

                pos++;
            }
        }
        else{

            tokens.push_back(
                Token::makeLiteral(data[pos])
            );

            insertHash(data, pos, head, prev);

            pos++;
        }
    }

    return tokens;
}
*/

vector<unsigned char> decompressTokens(const vector<Token> &tokens){
    vector<unsigned char> data;

    for(const auto &token : tokens){
        if(token.type == LITERAL){
            data.push_back(token.literal);
        }else{
            int start = data.size() - token.match.offset;

            for(int i = 0; i < token.match.length; i++){
                data.push_back(data[start + i]);
            }
        }
    }
    
    return data;
}

void lz(std::string sourceFile, std::string destinationFile)
{
    std::ifstream src(sourceFile, std::ios::binary);
    if(!src){
        std::cout << "Error: can't load file" << endl;
        return;
    }

    std::ofstream dest(destinationFile, std::ios::binary);
    if(!dest){
        std::cout << "Error: couldn't create file" << endl;
        return;
    }

    bitwriter writer(dest);

    std::vector<int> head(HASH_SIZE, -1);
    std::vector<int> prev(WINDOW_SIZE, -1);

    std::vector<unsigned char> buffer(WINDOW_SIZE, 0);

    uint64_t originalSize = std::filesystem::file_size(sourceFile);
    dest.write((char*)&originalSize, sizeof(originalSize));

    uint64_t bytesLoaded = 0;
    uint64_t pos = 0;

    unsigned char byte;

    while(bytesLoaded < LOOKAHEAD_BUFFER &&
          src.read((char*)&byte, 1))
    {
        buffer[bytesLoaded % WINDOW_SIZE] = byte;
        bytesLoaded++;
    }

    while(pos < originalSize)
    {
        Match match = findBestMatch(buffer, pos, head, prev, bytesLoaded);

        if(match.length >= MIN_MATCH)
        {
            writer.writeBit(1);
            writer.writeBits(match.offset, 12);
            writer.writeBits(match.length, 7);

            for(int i = 0; i < match.length; i++)
            {
                insertHash(buffer, pos + i, head, prev);
            }

            pos += match.length;

            // refill lookahead
            while(bytesLoaded < pos + LOOKAHEAD_BUFFER &&
                  bytesLoaded < originalSize &&
                  src.read((char*)&byte, 1))
            {
                buffer[bytesLoaded % WINDOW_SIZE] = byte;
                bytesLoaded++;
            }
        }
        else
        {
            writer.writeBit(0);

            writer.writeBits(
                buffer[pos % WINDOW_SIZE],
                8
            );

            insertHash(buffer, pos, head, prev);

            pos++;

            // refill one byte
            if(bytesLoaded < originalSize &&
               src.read((char*)&byte, 1))
            {
                buffer[bytesLoaded % WINDOW_SIZE] = byte;
                bytesLoaded++;
            }
        }
    }

    writer.flush();
}

void unlz(std::string sourceFile, std::string destinationFile)
{
    std::ifstream src(sourceFile, std::ios::binary);
    if(!src){
        std::cout << "Error: couldn't open compressed file" << endl;
        return;
    }

    std::ofstream dest(destinationFile, std::ios::binary);
    if(!dest){
        std::cout << "Error: couldn't create output file" << endl;
        return;
    }

    bitreader reader(src);

    uint64_t originalSize = 0;
    src.read((char*)&originalSize, sizeof(originalSize));

    std::vector<unsigned char> buffer(WINDOW_SIZE, 0);

    uint64_t pos = 0;

    while(pos < originalSize)
    {
        bool type = reader.readBit();

        if(type == 0)
        {
            unsigned char literal =
                (unsigned char)reader.readBits(8);

            buffer[pos % WINDOW_SIZE] = literal;

            dest.put(literal);

            pos++;
        }
        else
        {
            int offset = reader.readBits(12);
            int length = reader.readBits(7);

            uint64_t candidate = pos - offset;

            for(int i = 0; i < length; i++)
            {
                unsigned char byte = buffer[(candidate + i) % WINDOW_SIZE];

                buffer[pos % WINDOW_SIZE] = byte;

                dest.put(byte);

                pos++;
            }
        }
    }
}