#ifndef COMPRESSION_H
#define COMPRESSION_H

#include <string>
#include <unordered_map>
#include <vector>

// ===================== 工具函数 =====================
std::string readFile(const std::string& filename);
void writeFile(const std::string& filename, const std::string& data);
int findOptimalBlockSize(const std::string& text);

// ===================== Huffman =====================
struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

void compressHuffman(const std::string& inputFile, const std::string& outputFile);
void decompressHuffman(const std::string& inputFile, const std::string& outputFile);

// ===================== Shannon–Fano =====================
struct SFNode {
    char ch;
    int freq;
    std::string code;
};

void compressShannonFano(const std::string& inputFile, const std::string& outputFile);
void decompressShannonFano(const std::string& inputFile, const std::string& outputFile);

#endif // COMPRESSION_H
