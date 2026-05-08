#pragma once

#include<string>
#include<fstream>
#include <cstdint>
#include <vector>
using namespace std;

struct Code{
    uint32_t bits;
    uint8_t length;
};

typedef struct node
{
    unsigned char character;     // better to go with unsigned since it reads raw bytes
    int weight;
    node *left;
    node *right;
} node;

class minheap
{
private:
    int left(int x);
    int right(int x);
    int parent(int x);

public:
    vector<node *> heap;

    void heapify();
    node *del_node();
    void insert(node *val);
};

void DFS(node* root, vector<Code> &symbolTable, uint32_t bits, uint8_t length);
void writeTree(node* root, ofstream& file);
node* readTree(ifstream &file);
void freeTree(node* root);
void huffman(string sourceFile, string destinationFile);
void deHuffman(string sourceFile, string destinationFile);
