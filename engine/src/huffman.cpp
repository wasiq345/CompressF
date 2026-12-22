    #include "../include/huffman.hpp"

    void Huffman :: printCodes(Node* root, string str, unordered_map<char, string>& huffmanCode)
    {
        if (root == nullptr) return;
        if (!root->left && !root->right) {
            huffmanCode[root->ch] = str;
        }

        printCodes(root->left, str + "0", huffmanCode);
        printCodes(root->right, str + "1", huffmanCode);
    }

    void Huffman ::buildHuffmanTree(string_view text)
    {
        unordered_map<char, int> freq;
        for (char ch : text) {
            freq[ch]++;
        }
        priority_queue<Node*, vector<Node*>, compare> pq;
        for (auto pair : freq) {
            pq.push(new Node(pair.first, pair.second));
        }

        while (pq.size() != 1) {
            Node* left = pq.top();
            pq.pop();
            Node* right = pq.top();
            pq.pop();

            int sum = left->freq + right->freq;
            pq.push(new Node('\0', sum, left, right));
        }

        root = pq.top();
    }

    string Huffman :: encodeHuffman(string_view text) {
        buildHuffmanTree(text);
        unordered_map<char, string> huffmanCode;
        printCodes(root, "", huffmanCode);

        string encodedString = "";
        for (auto ch : text) {
            encodedString += huffmanCode[ch];
        }
        return encodedString;
    }

    string Huffman :: decodeHuffman(string_view str) {
            Node* curr = root;
            string decodedString = "";
            for (char bit : str) {
                if (bit == '0') {
                    curr = curr->left;
                }
                else {
                    curr = curr->right;
                }
                if (!curr->left && !curr->right) {
                    decodedString += curr->ch;
                    curr = root;
                }
            }
            return decodedString;
    }