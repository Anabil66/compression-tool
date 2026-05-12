#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <fstream>
#include "token_encoder.hpp"
#include "bitwriter.hpp"
using namespace std;

const int SEARCH_BUFFER = 4096;
const int LOOKAHEAD_BUFFER = 64;
const int WINDOW_SIZE = SEARCH_BUFFER + LOOKAHEAD_BUFFER;
const int MIN_MATCH = 3;

const int HASH_SIZE = 1 << 16;
const int WINDOW_MASK = SEARCH_BUFFER - 1;
 const int BLOCK_SIZE = 50000;



Match findBestMatch(vector<unsigned char>& buffer, int currentPos, vector<int>& head, vector<int>& prev, uint64_t bytesRead);

void lz(string sourceFile, string destinationFile);

void unlz(string sourceFile, string destinationFile);