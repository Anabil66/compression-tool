#include "token_encoder.hpp"
#include <stdexcept>

EncodedValue encodeLength(int length)
{
    for (auto entry : lengthTable)
    {
        if (length >= entry.min &&
            length <= entry.max)
        {
            EncodedValue result;

            result.symbol = entry.symbol;

            result.extraBits =
                length - entry.min;

            result.extraBitCount =
                entry.extraBitCount;

            return result;
        }
    }

    throw std::runtime_error("Length out of range");
}


EncodedValue encodeOffset(int distance)
{
    for (auto entry : distanceTable)
    {
        if (distance >= entry.min &&
            distance <= entry.max)
        {
            EncodedValue result;

            result.symbol = entry.symbol;

            result.extraBits =
                distance - entry.min;

            result.extraBitCount =
                entry.extraBitCount;

            return result;
        }
    }

    throw std::runtime_error("Distance out of range");
}

void DFS(hNode *root, std::vector<hCode> &symbolTable, uint32_t bits, uint8_t length)
{
    if (!root)
        return;

    if (root->left == nullptr && root->right == nullptr)
    {
        int idx = root->symbol;
        symbolTable[idx].bits = bits;
        symbolTable[idx].bitlength = (length == 0) ? 1 : length;
        return;
    }

    DFS(root->left, symbolTable, bits << 1, length + 1);
    DFS(root->right, symbolTable, (bits << 1) | 1, length + 1);
}

HuffmanTree createHuffman(std::vector<uint32_t> &freqTable)
{

    minheap<hNode> huffmanHeap;

    for (int i = 0; i < freqTable.size(); i++)
    {
        if (freqTable[i] == 0)
            continue;

        hNode *temp = new hNode;
        temp->symbol = i;
        temp->weight = freqTable[i];
        temp->left = nullptr;
        temp->right = nullptr;

        huffmanHeap.insert(temp);
    }

    huffmanHeap.heapify();

    if(huffmanHeap.heap.empty()){
    hNode* dummy = new hNode;
    dummy->symbol = 0;
    dummy->weight = 1;
    dummy->left = nullptr;
    dummy->right = nullptr;
    huffmanHeap.insert(dummy);
}

    // create huffman tree

    while (huffmanHeap.heap.size() > 1)
    {
        hNode *_left = huffmanHeap.del_node();
        hNode *_right = huffmanHeap.del_node();

        hNode *internalNode = new hNode;
        internalNode->left = _left;
        internalNode->right = _right;
        internalNode->symbol = -1;
        internalNode->weight = _left->weight + _right->weight;

        huffmanHeap.insert(internalNode);
    }

    if (huffmanHeap.heap.empty())
    {
        return HuffmanTree{};
    }

    hNode *_root = huffmanHeap.del_node();

    HuffmanTree result;
    result.codes.resize(freqTable.size());

    DFS(_root, result.codes, 0, 0);
    result.root = _root;

    return result;
}

void writeTree( bitwriter& writer, hNode* root, int symbolBitCount)
{
    if(!root)
        return;

    bool isLeaf = root->left == nullptr && root->right == nullptr;

    if(isLeaf)
    {
        writer.writeBit(1);

        writer.writeBits(root->symbol,symbolBitCount);

        return;
    }

    writer.writeBit(0);

    writeTree(writer, root->left, symbolBitCount
    );

    writeTree(writer, root->right, symbolBitCount);
}

hNode * readTree(bitreader &reader, int bitCount) {
    
    bool flag = reader.readBit();
    // std::cout << "readTree flag: " << flag << " bitCount: " << bitCount << endl;

    if(flag){
        hNode* leaf = new hNode;
        leaf->symbol = reader.readBits(bitCount);       // 9 for litlen 5 for offset
        leaf->left = nullptr;
        leaf->right = nullptr;
        return leaf;
    }

    hNode * root = new hNode;
    root->symbol = -1;
    root->left = readTree(reader, bitCount);
    root->right = readTree(reader, bitCount);
    return root;

}

void writeEncodedValue(bitwriter& writer, EncodedValue ev, std::vector<hCode>& table)
{
    hCode code = table[ev.symbol];

    writer.writeBits(code.bits, code.bitlength);

    if(ev.extraBitCount > 0)
    {
        writer.writeBits(ev.extraBits, ev.extraBitCount);
    }
}

int decodeTree(bitreader& reader, hNode* root) {
    /* returns the symbol in EncodedValue by reading a the bits from source file till a valid 
    symbol is decoded from the respective huffman tree
    */
    hNode* node = root;
    while (node->left != nullptr || node->right != nullptr) {
        bool bit = reader.readBit();
        node = bit ? node->right : node->left;
    }
    return node->symbol;
}

void deleteTree(hNode* &root){
    if(!root->left & !root->right){
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);

    delete root;

}

int decodeLength(bitreader &reader, int symbol){
    for(const auto & it : lengthTable){
        if(symbol == it.symbol){
            int extraBitCount = it.extraBitCount;
            int precision = reader.readBits(extraBitCount);
            return it.min + precision;
        }
    }
    throw std::runtime_error("Invalid length symbol");
}

int decodeOffset(bitreader &reader, int symbol){
    for(const auto & it : distanceTable){
        if(symbol == it.symbol){
            int extraBitCount = it.extraBitCount;
            int precision = reader.readBits(extraBitCount);
            return it.min + precision;
        }
    }
    throw std::runtime_error("Invalid offset symbol");
}