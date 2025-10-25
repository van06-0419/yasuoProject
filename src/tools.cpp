#include <iostream>
#include <fstream>
#include <string>
#include "../include/compression.h"

using namespace std;

string readFile(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла: " << filename << endl;
        return "";
    }
    return string((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
}

void writeFile(const string& filename, const string& data) {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        cerr << "Ошибка записи файла: " << filename << endl;
        return;
    }
    file.write(data.c_str(), data.size());
}

int findOptimalBlockSize(const string& text) {
    int n = text.size();
    if (n < 1024) return 1;
    if (n < 4096) return 2;
    if (n < 16384) return 4;
    return 8;
}
