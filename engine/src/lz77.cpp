#include "../include/lz77.hpp"


void LZ77 :: lz77Compress(const std::string& text) {
    size_t i = 0;
    while (i < text.size()) {
        size_t maxMatchLength = 0;
        size_t maxMatchDistance = 0;
        size_t startWindow = (i < MAX_WINDOW_SIZE) ? 0 : i - MAX_WINDOW_SIZE;

        for (size_t j = startWindow; j < i; ++j) {
            size_t matchLength = 0;
            while (text[i + matchLength] == text[j + matchLength]) {
                matchLength++;
                if (i + matchLength >= text.size() || j + matchLength >= i) {
                    break;
                }
            }

            if (matchLength > maxMatchLength) {
                maxMatchLength = matchLength;
                maxMatchDistance = i - j;
            }
        }

        if (maxMatchLength == 0) {
            maxMatchDistance = 0;
            maxMatchLength = 0;
        }

        tokens.emplace_back(maxMatchDistance, maxMatchLength, text[i + maxMatchLength]);
        i += maxMatchLength + 1;
    }
}


void LZ77 :: parseTokensFromString(const std::string& tokenStr) {
    std::istringstream tokenStream(tokenStr);
    char delimiter;
    size_t offset, length;
    char nextChar;

    while (tokenStream >> delimiter) {
        if (delimiter != '(') {
            throw std::runtime_error("Invalid token format");
        }
        if (!(tokenStream >> offset >> delimiter) || delimiter != ',') {
            throw std::runtime_error("Invalid token format");
        }
        if (!(tokenStream >> length >> delimiter) || delimiter != ',') {
            throw std::runtime_error("Invalid token format");
        }
        if (!(tokenStream >> nextChar >> delimiter) || delimiter != ')') {
            throw std::runtime_error("Invalid token format");
        }
        tokens.emplace_back(offset, length, nextChar);
    }
}


std::string LZ77 :: lz77Decompress() {
    std::string decompressedText;
    for (const LZ77Token& token : tokens) {
        if (token.length > 0) {
            size_t startPos = decompressedText.size() - token.offset;
            for (size_t i = 0; i < token.length; ++i) {
                decompressedText += decompressedText[startPos + i];
            }
        }
        decompressedText += token.nextChar;
    }
    return decompressedText;
}


std::string LZ77 :: lz77DecompressFromString(const std::string& tokenStr) {
    parseTokensFromString(tokenStr);
    return lz77Decompress();
}

std::string LZ77 :: compressTokensToString() {
    std::stringstream ss;
    for (const auto& token : tokens) {
        ss << "(" << token.offset << "," << token.length << "," << token.nextChar << ")";
    }
    return ss.str();
}
