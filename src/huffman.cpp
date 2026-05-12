#include <iostream>
#include "huffman.hpp"
using namespace std;

void DFS(node *root, vector<Code> &symbolTable, uint32_t bits, uint8_t length)
{
    if (!root)
        return;

    if (root->left == nullptr && root->right == nullptr)
    {
        int idx = root->character;
        symbolTable[idx].bits = (length == 0) ? 0 : bits;
        symbolTable[idx].length = (length == 0) ? 0 : length;
        return;
    }

    DFS(root->left, symbolTable, bits << 1, length + 1);
    DFS(root->right, symbolTable, (bits << 1) | 1, length + 1);
}

void writeTree(node *root, ofstream &file)
{
    if (!root)
        return;

    if (root->left == nullptr && root->right == nullptr)
    {
        file.put(1);
        file.put(root->character);
        return;
    }
    file.put(0);
    writeTree(root->left, file);
    writeTree(root->right, file);
}

node *readTree(ifstream &file)
{
    unsigned char flag;

    if (!file.read((char *)&flag, 1))
        return nullptr; // critical

    if (flag == 1)
    {
        unsigned char buff;
        if (!file.read((char *)&buff, 1))
            return nullptr;

        node *leaf = new node;
        leaf->character = buff;
        leaf->left = nullptr;
        leaf->right = nullptr;
        return leaf;
    }

    node *root = new node;
    root->character = '\0';
    root->left = readTree(file);
    root->right = readTree(file);
    return root;
}

void freeTree(node *root)
{
    if (!root)
        return;

    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void huffman(string sourceFile, string destinationFile)
{
    // load the file
    ifstream src(sourceFile, ios::binary);
    if (!src)
    {
        cout << "Error: Can't load file" << endl;
        return;
    }

    // read the characters(bytes) and their frequencies
    vector<int> frequencyTable(256, 0);
    unsigned char buffer;
    while (src.read((char *)&buffer, sizeof(buffer)))
    {
        frequencyTable[buffer]++;
    }

    // check for empty file
    long long originalSize = 0; // originalSize counts the total number of characters to be encoded
    for (int it : frequencyTable)
    {
        originalSize += it;
    }
    if (originalSize == 0)
    {
        cout << "File is empty" << endl;
        return;
    }

    // store the values in a heap structure and heapify
    minheap<node> huffmanHeap;
    for (int i = 0; i < 256; i++)
    {
        if (frequencyTable[i] == 0)
            continue; // weight == 0 nodes are redundant

        node *temp = new node;
        temp->character = i;
        temp->weight = frequencyTable[i];
        temp->left = nullptr;
        temp->right = nullptr;
        huffmanHeap.heap.push_back(temp);
    }
    huffmanHeap.heapify();

    // create the huffman tree

    while (huffmanHeap.heap.size() > 1)
    {
        node *_left = huffmanHeap.del_node();
        node *_right = huffmanHeap.del_node();

        node *internalNode = new node;
        internalNode->left = _left;
        internalNode->right = _right;
        internalNode->character = '\0';
        internalNode->weight = _left->weight + _right->weight;

        huffmanHeap.insert(internalNode);
    }
    node *root = huffmanHeap.del_node();

    // create variable lenght codes and store in symbol table
    vector<Code> symbolTable(256);
    DFS(root, symbolTable, 0, 0);

    // write into destination file
    src.clear();
    src.seekg(0);

    ofstream dest(destinationFile, ios::binary);
    if (!dest)
    {
        cout << "Error: Couldn't create file" << endl;
        return;
    }

    // write tree and original size
    writeTree(root, dest);
    dest.write((char *)&originalSize, sizeof(originalSize));

    Code code;
    unsigned char bit = 0;
    int bitcount = 0; // helper variables

    while (src.read((char *)&buffer, sizeof(buffer)))
    {
        if (symbolTable[(int)buffer].length == 0)
        {
            cout << "missing character" << (int)buffer << endl;
        }
        code = symbolTable[(int)buffer];

        for (int i = code.length - 1; i >= 0; i--)
        {
            bit <<= 1;

            if ((code.bits >> i) & 1)
            {
                bit |= 1;
            }

            bitcount++;

            if (bitcount == 8)
            {
                dest.put(bit);
                bit = 0;
                bitcount = 0;
            }
        }
    }

    if (bitcount > 0)
    {
        bit <<= (8 - bitcount);
        dest.put(bit);
    }
    freeTree(root);
}

void deHuffman(string sourceFile, string destinationFile)
{
    ifstream src(sourceFile, ios::binary);
    if (!src)
    {
        cout << "Error: can't load file" << endl;
        return;
    }

    node *root = readTree(src);
    long long originalSize;
    src.read((char *)&originalSize, sizeof(originalSize));

    ofstream dest(destinationFile, ios::binary);
    if (!dest)
    {
        cout << "Error: couldn't create file" << endl;
        return;
    }

    long long decodedCharacters = 0;

    unsigned char buffer;
    node *temp = root;

    while (src.read((char *)&buffer, sizeof(buffer)))
    {
        for (int i = 7; i >= 0; i--)
        {
            int bit = (buffer & (1 << i)) >> i;

            if (bit == 0)
            {
                temp = temp->left;
            }
            else
            {
                temp = temp->right;
            }

            if (!temp->left && !temp->right)
            {
                dest.put(temp->character);
                temp = root;
                decodedCharacters++;
            }
            if (decodedCharacters == originalSize)
            {
                return;
            }
        }
    }
    freeTree(root);
    freeTree(temp);
}