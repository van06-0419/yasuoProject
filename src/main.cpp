#include <iostream>
#include "../include/compression.h"

using namespace std;

int main() {
    cout << "Выберите действие:\n";
    cout << "1 - заархивировать файл\n";
    cout << "2 - разархихивировать файл\n";
    int choice;
    cin >> choice;

    string inputFile, outputFile;
    cout << "введите имя входногощего файла: ";
    cin >> inputFile;
    cout << "введите имя выходного файла: ";
    cin >> outputFile;

    if (choice == 1) {
        cout << "выберите алгоритм:\n1 - хоффман\n2 - шеннон-фано\n";
        int alg;
        cin >> alg;

        int blockSize = findOptimalBlockSize(readFile(inputFile));
        cout << "оптимальная длина блока: " << blockSize << endl;

        if (alg == 1)
            compressHuffman(inputFile, outputFile);
        else
            compressShannonFano(inputFile, outputFile);
    }
    else if (choice == 2) {
        cout << "введите тип алгоритма (1 - хоффман, 2 - шеннон-фано): ";
        int alg;
        cin >> alg;
        if (alg == 1)
            decompressHuffman(inputFile, outputFile);
        else
            decompressShannonFano(inputFile, outputFile);
    }
    else {
        cout << "неверный выбор!" << endl;
    }

    return 0;
}