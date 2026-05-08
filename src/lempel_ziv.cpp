#include <iostream>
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

Match findBestMatch(vector<unsigned char>& buffer, int currentPos, vector<int>& head, vector<int>& prev)
{
    Match best;
    best.offset = 0;
    best.length = 0;

    if(currentPos + 2 >= buffer.size())
        return best;

    int h = hashFunc(buffer[currentPos], buffer[currentPos + 1], buffer[currentPos + 2]);

    int candidate = head[h];

    int attempts = 0;
    const int MAX_CHAIN = 64;

    while(candidate != -1 &&
          attempts < MAX_CHAIN)
    {   

        if(candidate >= currentPos)
        break;

 
        if(currentPos - candidate >= SEARCH_BUFFER)
            break;

        int length = 0;

        while(length < LOOKAHEAD_BUFFER &&
            currentPos + length < buffer.size() &&
            candidate + length < buffer.size() &&
            buffer[candidate + length] ==
            buffer[currentPos + length])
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

void lz(string sourceFile, string destinationFile){
    ifstream src(sourceFile, ios::binary);
    if(!src){
        cout << "Error: can't load file" << endl;
        return;
    }

    ofstream dest(destinationFile, ios::binary);
    if(!dest){
        cout << "Error: couldn't create file" << endl;
        return;
    }

    bitwriter writer(dest);

    vector<Token> tokenBuffer;
    vector<unsigned char> rawBuffer;
    unsigned char buffer;
    //uint64_t sizeLoaded = 0;

    while(src.read((char*)&buffer, sizeof(buffer))){
        
        // sizeLoaded++;
        rawBuffer.push_back(buffer);

        // if(sizeLoaded%(SEARCH_BUFFER*2) != 0) continue;
        }
    tokenBuffer = generateTokens(rawBuffer);

    
    uint64_t tokenCount = tokenBuffer.size();
    dest.write((char*)&tokenCount, sizeof(tokenCount));

        for(const auto &it: tokenBuffer){
            if(it.type == LITERAL){      
                writer.writeBit(0);
                writer.writeBits(it.literal,8);
                
            }else{
                writer.writeBit(1);
                writer.writeBits(it.match.offset, 12);
                writer.writeBits(it.match.length, 7);
            }
        }
        writer.flush();

        cout << "Tokens written: " << tokenCount << endl;
        cout << "Bytes compressed: " << rawBuffer.size();
        tokenBuffer.clear();
        rawBuffer.clear();

}

void unlz(string sourceFile, string destinationFile){
    ifstream src(sourceFile, ios::binary);
    if(!src){
        cout << "Error: can't load file" << endl;
        return;
    }

    ofstream dest(destinationFile, ios::binary);
    if(!dest){
        cout << "Error: couldn't create file" << endl;
        return;
    }

 
    vector<Token> tokenBuffer;
    vector<unsigned char> rawBuffer;
    unsigned char buffer;
    

    uint64_t tokenCount;
    src.read((char*)&tokenCount, sizeof(tokenCount));
    uint64_t tokensRead = 0;

    bitreader reader(src);

    while(tokensRead < tokenCount){
        Token inputToken;

        bool type = reader.readBit();
        if(type == 0){
            inputToken.type = LITERAL;
            inputToken.literal = reader.readBits(8);
            tokenBuffer.push_back(inputToken);
            // cout << "R LITERAL " << inputToken.literal << endl;
        }else{
            inputToken.type = MATCH;
            inputToken.match.offset = reader.readBits(12);
            inputToken.match.length = reader.readBits(7);
            tokenBuffer.push_back(inputToken);
            // cout << "R MATCH OFFSET = " << inputToken.match.offset << " LENGTH = " << inputToken.match.length << endl;
        }
        tokensRead++;
    }

    rawBuffer = decompressTokens(tokenBuffer);
    for(unsigned char it : rawBuffer){
        dest.write((char*)&it, sizeof(it));
    }

    cout << "Tokens read: " << tokensRead <<" Token buffer size = " << tokenBuffer.size() << endl;
    cout << "Bytes decoded: " << rawBuffer.size() << endl;
    
}