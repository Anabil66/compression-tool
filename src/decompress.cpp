#include <iostream>
#include <filesystem>
#include <string>
#include <stdexcept>
#include "lempel_ziv.hpp"

namespace fs = std::filesystem;

fs::path makeUniquePath(fs::path path)
{
    if(!fs::exists(path))
        return path;

    fs::path parent = path.parent_path();
    std::string stem = path.stem().string();
    std::string ext = path.extension().string();

    int count = 1;

    while(true)
    {
        fs::path candidate =
            parent / (stem + "(" + std::to_string(count) + ")" + ext);

        if(!fs::exists(candidate))
            return candidate;

        count++;
    }
}

void decompressFile(std::istream &source, std::string destination){
    uint32_t fileNameLen;
    source.read((char*)&fileNameLen, sizeof(fileNameLen));

    std::string fileName(fileNameLen, '\0');
    source.read(&fileName[0], fileNameLen);

    fs::path outPath = fs::path(destination) / fileName;

    outPath = makeUniquePath(outPath);

    std::ofstream dest(outPath, std::ios::binary);

    unlz(source, dest);


}

void decompressDirectory(std::istream &source, std::string destination)
{
    uint32_t dirNameLen;
    source.read((char*)&dirNameLen, sizeof(dirNameLen));

    std::string dirName(dirNameLen, '\0');
    source.read(&dirName[0], dirNameLen);

    fs::path dirPath = fs::path(destination) / dirName;
    dirPath = makeUniquePath(dirPath);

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
            std::cout << "Usage: decompress <source> <destination>\nArguments:\nsource:     \tpath to the .mzp file to decompress\ndestination:\tpath to the directory where file will be extracted\n            \tuse . for current directory\n\nIMPORTANT: always enclose the paths in double quotes \"<path>\" to avoid any plausible errors";
        }
        else
        {
            std::cout << "Error: not enough arguments\n";
        }
    }

    else if(argc == 3)
    {
        std::string destination = argv[2];

        if(source[0] == '.' && source[1] == '/'){
            source = (fs::current_path() / source.substr(2)).string();
        }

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