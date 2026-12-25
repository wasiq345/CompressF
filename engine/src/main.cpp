#include<iostream>
#include "../include/huffman.hpp"
#include "../include/lz77.hpp"

using std::cout, std::cin;

int main()
{
    string text = "HUFFMAN";
    LZ77 lz77;
    cout << "Original String: " << text << "\n";
    cout << "Size of original String: " << text.size() << "\n"; 
    lz77.lz77Compress(text);
    string lz77Compressed = lz77.compressTokensToString();
    cout << "Compressed String: " << lz77Compressed << "\n";
    // cout << "Decompressed String: " << lz77.lz77Decompress();
    cout << "Sedning to Huffman...\n";
    Huffman huffman;
    string encodedString = huffman.encodeHuffman(lz77Compressed);
    string decodedString = huffman.decodeHuffman(encodedString);

    cout << "Huffman encoded: " << encodedString << "\n";
    cout << "Size of huffman encoded: " << encodedString.size() << "\n";
    cout << "Huffman decoded: " << decodedString << "\n";

    // cout << "Encoded String: " << encodedString << "\n";
    // cout << "Decoded String: " << decodedString << "\n";
    return 0;
}