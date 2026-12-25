#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<sstream>

struct LZ77Token {
    size_t offset;  
    size_t length;  
    char nextChar;  
    LZ77Token(size_t offset, size_t length, char nextChar) : offset(offset), length(length), nextChar(nextChar) {}
};

class LZ77 {
    static const size_t MAX_WINDOW_SIZE = 1024;
    std::vector<LZ77Token> tokens;
    public:
    LZ77() = default;
    void lz77Compress(const std::string& text);
    void parseTokensFromString(const std::string& tokenStr);
    std::string lz77Decompress();
    std::string lz77DecompressFromString(const std::string& tokenStr);
    std::string compressTokensToString();
};

