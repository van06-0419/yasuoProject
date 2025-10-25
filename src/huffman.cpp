#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <bitset>
#include <algorithm>
#include "../include/compression.h"

using namespace std;

struct Compare {
    bool operator()(Node* a, Node* b) { return a->freq > b->freq; }
};

void buildHuffmanCodes(Node* root, const string& str, unordered_map<char, string>& codes) {
    if (!root) return;
    if (!root->left && !root->right)
        codes[root->ch] = str;
    buildHuffmanCodes(root->left, str + "0", codes);
    buildHuffmanCodes(root->right, str + "1", codes);
}

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void compressHuffman(const string& inputFile, const string& outputFile) {
    string text = readFile(inputFile);
    if (text.empty()) {
        cerr << "Ошибка: пустой файл!" << endl;
        return;
    }

    unordered_map<char, int> freq;
    for (char c : text) freq[c]++;

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& p : freq)
        pq.push(new Node(p.first, p.second));

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* node = new Node('\0', left->freq + right->freq);
        node->left = left;
        node->right = right;
        pq.push(node);
    }

    Node* root = pq.top();
    unordered_map<char, string> codes;
    buildHuffmanCodes(root, "", codes);

    string encoded;
    for (char c : text) encoded += codes[c];

    string byteData;
    for (size_t i = 0; i < encoded.size(); i += 8) {
        string byteStr = encoded.substr(i, 8);
        while (byteStr.size() < 8) byteStr += '0';
        bitset<8> bits(byteStr);
        byteData.push_back(static_cast<char>(bits.to_ulong()));
    }

    ofstream out(outputFile, ios::binary);
    string header = "HUFF";
    out.write(header.c_str(), 4);

    size_t dictSize = codes.size();
    out.write(reinterpret_cast<char*>(&dictSize), sizeof(size_t));
    for (auto& p : codes) {
        out.put(p.first);
        size_t len = p.second.size();
        out.write(reinterpret_cast<char*>(&len), sizeof(size_t));
        out.write(p.second.c_str(), len);
    }
    out.write(byteData.c_str(), byteData.size());
    out.close();

    deleteTree(root);
    cout << "Файл успешно заархивирован (Хаффман): " << outputFile << endl;

    ifstream orig(inputFile, ios::binary | ios::ate);
    ifstream comp(outputFile, ios::binary | ios::ate);
    double origSize = orig.tellg();
    double compSize = comp.tellg();
    orig.close(); comp.close();
    cout << "Размер исходного файла: " << origSize << " байт\n";
    cout << "Размер сжатого файла: " << compSize << " байт\n";
    cout << "Коэффициент сжатия: " << (compSize / origSize * 100) << "%\n";
}

void decompressHuffman(const string& inputFile, const string& outputFile) {
    ifstream in(inputFile, ios::binary);
    if (!in.is_open()) {
        cerr << "Ошибка открытия файла!" << endl;
        return;
    }

    char header[5] = {};
    in.read(header, 4);
    if (string(header) != "HUFF") {
        cerr << "Неверный формат файла!" << endl;
        return;
    }

    size_t dictSize;
    in.read(reinterpret_cast<char*>(&dictSize), sizeof(size_t));
    unordered_map<string, char> reverseCodes;
    for (size_t i = 0; i < dictSize; ++i) {
        char c = in.get();
        size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        string code(len, '\0');
        in.read(&code[0], len);
        reverseCodes[code] = c;
    }

    string encodedBytes((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    string bitStream;
    for (unsigned char c : encodedBytes) {
        bitset<8> bits(c);
        bitStream += bits.to_string();
    }

    string decoded, current;
    for (char bit : bitStream) {
        current += bit;
        if (reverseCodes.count(current)) {
            decoded += reverseCodes[current];
            current.clear();
        }
    }

    writeFile(outputFile, decoded);
    cout << "Файл успешно разархивирован (Хаффман): " << outputFile << endl;
}