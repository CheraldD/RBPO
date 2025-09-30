// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++, C#, and Java: https://pvs-studio.com
#include "Cipher.h"

Cipher::Cipher(int key, const string& s)
{
    if (key > getValidText(s).size()/2)
        throw Error(string("Invalid key"));
    n = key;
    m = ((getValidText(s).size() - 1)/n + 1);
    value = new char * [m];
    for (int i = 0; i < m; i++) {
        value[i] = new char [n];
    }
}
Cipher::Cipher(const Cipher& other)
{
    // 1. Копируем простые типы данных
    m = other.m;
    n = other.n;

    // 2. Выделяем память под новый массив указателей.
    //    Это создаёт "контейнер" для строк.
    value = new char* [m];

    // 3. В цикле выделяем память под каждую строку и копируем её содержимое.
    //    Это создаёт "содержимое".
    for (int i = 0; i < m; i++) {
        value[i] = new char [n];
        // Используем memcpy для эффективного копирования блока памяти,
        // так как мы знаем точный размер.
        memcpy(value[i], other.value[i], n * sizeof(char));
    }
}
Cipher& Cipher::operator=(const Cipher& other)
{
    if (this != &other) {
        Cipher temp(other);

        std::swap(value, temp.value);
        std::swap(m, temp.m);
        std::swap(n, temp.n);

    }
    return *this;
}
string Cipher::encrypt(const string& open_text)
{
//заполнение таблицы " "
    for (int i=0; i < m; i++)
        for (int j=0; j < n; j++)
            value[i][j] = '*';
//заполнение таблицы текстом
    for (int i = 0; i < getValidText(open_text).size(); i ++)
        value[i/n][i%n] = getValidText(open_text)[i];
//вывод таблицы в строку
    string cipher_text;
    for (int i = n - 1; i >= 0; i --)
        for (int j = 0; j < m; j++)
            cipher_text = cipher_text + value[j][i];
    return cipher_text;
}

string Cipher::decrypt(const string& cipher_text)
{
    //заполнение таблицы " "
    for (int i=0; i < m; i++)
        for (int j=0; j < n; j++)
            value[i][j] = '*';
//заполнение таблицы текстом
    for (int i = 0; i < getValidText(cipher_text).size(); i ++)
        value[i%m][i/m] = getValidText(cipher_text)[i];
//вывод таблицы в строку
    string open_text;
    for (int i = 0; i < m; i ++)
        for (int j = n - 1; j >= 0; j--)
            open_text = open_text + value[i][j];
    return open_text;
}

Cipher::~Cipher()
{
    for (int i = 0; i < m; i++) {
        delete [] value[i];
    }
    delete [] value;
}


string Cipher::getValidText(const string& s)
{
    string tmp(s);
    if (s.empty())
        throw Error("Empty text");
    for (auto c:tmp)
        if (!isalpha(c)) {
            throw Error(string("Invalid text"));
        }
    return tmp;
}
