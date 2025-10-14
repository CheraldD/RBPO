// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++, C#, and Java: https://pvs-studio.com
#pragma once
#include <string>
#include <stdexcept>
#include <cstring>
using namespace std;

class Cipher
{
    char** value;
    int m, n; // строки и столбцы
    string getValidText(const string& s);
public:
    Cipher() = delete;
    Cipher(int key, const string& s);
    Cipher(const Cipher& other); // Конструктор копирования
    Cipher& operator=(const Cipher& other); // Оператор присваивания
    string encrypt(const string& open_text);  //зашифрование
    string decrypt(const string& cipher_text);//расшифрование
    ~Cipher();
};

class Error: public invalid_argument {
public:
    explicit Error (const string& what_arg):
        invalid_argument(what_arg) {}
    explicit Error (const char* what_arg):
        invalid_argument(what_arg) {}
};
