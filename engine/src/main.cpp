#include<iostream>
#include "../include/huffman.hpp"

using std::cout, std::cin;

int main()
{
    string text = "HUFFMAN";
    Huffman huffman;
    string encodedString = huffman.encodeHuffman(text);
    string decodedString = huffman.decodeHuffman(encodedString);

    cout << "Original String: " << text << "\n";
    cout << "Encoded String: " << encodedString << "\n";
    cout << "Decoded String: " << decodedString << "\n";
    return 0;
}