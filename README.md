#command line compression tool using DEFLATE and custom archive format(.mzp)

##build

run the Makefile(g++ -std=c++17)

$make

if your RTE doesn't support Makefiles run the following - 

g++ -std=c++17 -Iinclude -c src/lempel_ziv.cpp -o build/lempel_ziv.o

g++ -std=c++17 -Iinclude -c src/token_encoder.cpp -o build/token_encoder.o

g++ -std=c++17 -Iinclude -c src/bitwriter.cpp -o build/bitwriter.o

g++ -std=c++17 -Iinclude src/compress.cpp build/lempel_ziv.o build/token_encoder.o build/bitwriter.o -o bin/compress.exe

g++ -std=c++17 -Iinclude src/decompress.cpp build/lempel_ziv.o build/token_encoder.o build/bitwriter.o -o bin/decompress.exe

or more simply

g++ -std=c++17 -Iinclude src/compress.cpp src/lempel_ziv.cpp src/token_encoder.cpp src/bitwriter.cpp -o bin/compress.exe

g++ -std=c++17 -Iinclude src/decompress.cpp src/lempel_ziv.cpp src/token_encoder.cpp src/bitwriter.cpp -o bin/decompress.exe

##usage

-On windows, add the path .../DEFLATE/bin to environment varaibles 

-Otherwise the user has to be in .../DEFLATE/bin to use the binaries.

-Moreover the executables need to be run as ./compress.exe and ./decompress.exe

use help arguement with compress/decompress for the following instructions

$compress help

Usage: compress <source> <destination>

Arguements:

source:         path to the file/directory to compress

destination:    path to directory where output will be written

                use . for current directory


IMPORTANT: always enclose the paths in double quotes "<path>" to avoid any plausible errors


$decompress help

Usage: decompress <source> <destination>

Arguments:

source:         path to the .mzp file to decompress

destination:    path to the directory where file will be extracted

                use . for current directory


IMPORTANT: always enclose the paths in double quotes "<path>" to avoid any plausible errors


##project structure

include/

    bitwriter.hpp

    lempel_ziv.hpp

    minheap.hpp

    token_encoder.hpp

src/

    bitwriter.cpp

    compress.cpp

    decompress.cpp

    lempel_ziv.cpp

    token_encoder.cpp

##future improvements

-canonical huffman for lz tokens

-better token parsing system

-lazy matching for finding best match in lz encoding


## author
Anabil Roy