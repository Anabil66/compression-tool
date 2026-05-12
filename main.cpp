#include "lempel_ziv.hpp"
#include <iostream>
#include <filesystem>
using namespace std;

const string src = "assets/snail.bmp";
const string a = "snail.bmp";
const string b = "eg.lz";

int main(int argc, char** argv){
    if((string)argv[1] == "com"){
        lz(src,b);
    }if((string)argv[1] == "decom"){
        unlz(b,a);
    }if((string)argv[1] == "del"){
        filesystem::path file = b;
        filesystem::remove(file);
    }

}