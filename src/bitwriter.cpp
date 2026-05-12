
#include "bitwriter.hpp"

void bitwriter::writeBit(bool bit){
    buffer <<= 1;
     
    if(bit){
        buffer |= 1;
    }
    bitCount++;

    if(bitCount == 8){
        out.put(buffer);
        bitCount = 0;
        buffer = 0;
    }

}

void bitwriter:: writeBits(uint32_t value, int count){
    for(int i = count -1; i >=0; i--){
        bool bit = (value >> i)&1;
        writeBit(bit);
    }
}

void bitwriter::flush(){
    if(bitCount > 0){
        buffer <<= (8 - bitCount);
        out.put(buffer);
    }
} 


bool bitreader:: readBit(){

    if(bitsRemaining == 0){
        buffer = in.get();
        bitsRemaining = 8;
    }

    bool bit = (buffer >> (bitsRemaining - 1)) & 1;
    bitsRemaining--;
    
    return bit;
}

uint32_t bitreader:: readBits(int count){

    uint32_t value = 0;

    for(int i = 0; i < count; i++){
        
        value <<= 1;
        value |= readBit();
    }
    
    return value;
}