#include "lempel_ziv.hpp"
#include <iostream>
using namespace std;

const string src = "assets/eg.pdf";
const string a = "eg.pdf";
const string b = "eg.lz";

int main(int argc, char** argv){
    if((string)argv[1] == "com"){
        lz(src,b);
    }if((string)argv[1] == "decom"){
        unlz(b,a);
    }

}