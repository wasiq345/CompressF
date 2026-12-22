#pragma once
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

// A Huffman tree node
struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;
    Node(char ch, int freq)
        : ch(ch)
        , freq(freq)
        , left(nullptr)
        , right(nullptr)
    {
    }
    Node(char ch, int freq, Node* left, Node* right)
        : ch(ch)
        , freq(freq)
        , left(left)
        , right(right)
    {
    }
};

class Huffman {
    Node* root;
    public: 
    Huffman() : root(nullptr){}
    void buildHuffmanTree(string_view text);
    string decodeHuffman(string_view text);
    void printCodes(Node* root, string str, unordered_map<char, string>& huffmanCode);
    string encodeHuffman(string_view text);
};

// Comparison object to be used to order the heap
struct compare {
    bool operator()(Node* l, Node* r)
    {
        return l->freq > r->freq;
    }
};
