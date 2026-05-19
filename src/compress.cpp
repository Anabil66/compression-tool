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

void compressFile(std::string source, std::string destination)
{  
    fs::path sourcePath = source;
    std::string stemName = sourcePath.stem().string();
    std::string fileName = sourcePath.filename().string();

    fs::path outPath = fs::path(destination) / (stemName + ".mzp");

    outPath = makeUniquePath(outPath);

    std::ofstream dest(outPath, std::ios::binary);
    char f = 'f';
    dest.write(&f, 1);

    uint32_t fileNameLen = fileName.size();

    dest.write((char *)&fileNameLen, sizeof(fileNameLen));
    dest.write(fileName.c_str(), fileNameLen);

    lz(source, dest);
}

void traverseDirectory(const fs::path &current, std::ostream &dest)
{
    
    uint32_t entryCount = 0;
    for (const auto &entry : fs::directory_iterator(current))
        entryCount++;

    std::string dirName = current.filename().string();
    uint32_t dirNameLen = dirName.size();

    dest.write("d", 1);
    dest.write((char*)&dirNameLen, sizeof(dirNameLen));
    dest.write(dirName.c_str(), dirNameLen);
    dest.write((char*)&entryCount, sizeof(entryCount));

    for (const auto &entry : fs::directory_iterator(current))
    {
        if (fs::is_regular_file(entry))
        {
            std::string fileName = entry.path().filename().string();
            uint32_t fileNameLen = fileName.size();

            dest.write("f", 1);
            dest.write((char*)&fileNameLen, sizeof(fileNameLen));
            dest.write(fileName.c_str(), fileNameLen);
            lz(entry.path().string(), dest);
        }
        else if (fs::is_directory(entry))
        {
            traverseDirectory(entry.path(), dest);
        }
    }
}

void compressDirectory(std::string source, std::string destination)
{
    fs::path sourcePath = source;
    std::string stemName = sourcePath.stem().string();
    fs::path outPath = fs::path(destination) / (stemName + ".mzp");

    outPath = makeUniquePath(outPath);

    std::ofstream dest(outPath, std::ios::binary);

    traverseDirectory(sourcePath, dest);
}

void compress(std::string source, std::string destination)
{

    if (fs::is_regular_file(source))
    {
        compressFile(source, destination);
    }
    else if (fs::is_directory(source))
    {
        compressDirectory(source, destination);
    }
    else
    {
        std::cout << "Error: input is not a valid source" << std::endl;
    }
}

int main(int argc, char** argv)
{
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
            std::cout << "Usage: compress <source> <destination>\nArguements:\nsource:     \tpath to the file/directory to compress\ndestination:\tpath to directory where output will be written\n            \tuse . for current directory\n\nIMPORTANT: always enclose the paths in double quotes \"<path>\" to avoid any plausible errors";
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

        compress(source, destination);
    }

    else
    {
        std::cout << "Error: invalid arguments\n";
    }

    return 0;
}