#include <iostream>
#include <filesystem>
#include <string>
#include <stdexcept>
#include "lempel_ziv.hpp"

namespace fs = std::filesystem;

void decompressFile(std::istream &source, std::string destination){
    uint32_t fileNameLen;
    source.read((char*)&fileNameLen, sizeof(fileNameLen));

    std::string fileName(fileNameLen, '\0');
    source.read(&fileName[0], fileNameLen);

    std::cout << "filename: " << fileName << "\n";
    std::cout << "stream pos before unlz: " << source.tellg() << "\n";

    fs::path outPath = fs::path(destination) / fileName;

    std::ofstream dest(outPath, std::ios::binary);

    unlz(source, dest);

    std::cout << "stream pos after unlz: " << source.tellg() << "\n";

}

void decompressDirectory(std::istream &source, std::string destination)
{
    uint32_t dirNameLen;
    source.read((char*)&dirNameLen, sizeof(dirNameLen));

    std::string dirName(dirNameLen, '\0');
    source.read(&dirName[0], dirNameLen);

    fs::path dirPath = fs::path(destination) / dirName;
    fs::create_directory(dirPath);

    uint32_t entryCount;
    source.read((char*)&entryCount, sizeof(entryCount));

    for (uint32_t i = 0; i < entryCount; i++)
    {
        char type;
        source.read(&type, 1);

        if (type == 'f')
            decompressFile(source, dirPath.string());
        else if (type == 'd')
            decompressDirectory(source, dirPath.string());
        else
            throw std::runtime_error("Error: unexpected entry type");
    }
}

void decompress(std::string source, std::string destination){
    fs::path sourcePath = source;

    std::ifstream src(sourcePath, std::ios::binary);

    char type;
    src.read(&type, 1);

    if(type == 'f'){
        decompressFile(src, destination);
        std::cout << "stream pos after decompress: " << src.tellg() << "\n";
        std::cout << "file size: " << fs::file_size(sourcePath) << "\n";
    }else if(type == 'd'){
        decompressDirectory(src, destination);
    }else{
        throw std::runtime_error("Error: unexpected entry type");
    }
}

int main(int argc, char** argv){
     if(argc < 2)
    {
        std::cout << "Error: not enough arguments\n";
        return 1;
    }

    std::string source = argv[1];

    if(argc == 2)
    {
        if(source == "help")
        {
            std::cout << "Usage: decompress <source> <destination>\nArguments:\nsource:\tpath to the .mzp file to decompress\ndestination:\tpath to the directory where file will be extracted\n            \tuse . for current directory ";
        }
        else
        {
            std::cout << "Error: not enough arguments\n";
        }
    }

    else if(argc == 3)
    {
        std::string destination = argv[2];

        if(destination == ".")
        {
            destination = fs::current_path().string();
        }

        decompress(source, destination);
    }

    else
    {
        std::cout << "Error: invalid arguments\n";
    }

    return 0;   
}