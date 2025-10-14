// Для динамического тестирования.
#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>
// Деление значений одного вектора на значения другого.
// Сделать тест на переполнение буфера
void divide(std::vector<int> &first, const std::vector<int> &second)
{
    int count = std::min(first.size(), second.size());
    for (int i = 0; i < count; ++i)
        first[i] /= second[i];
}

// Умножение значений одного вектора на значения другого.
// Сделать тест на арифметическое переполнение
void multiply(std::vector<int> &first, const std::vector<int> &second)
{
    for (int i = 0; i < first.size(); ++i){
        if (second[i] != 0 and first[i] > std::numeric_limits<int>::max() / second[i]) {
            first[i]=0;
        }
        first[i] *= second[i];
    }
}

// Создание массива с единицами
// сделать тест на использование после выхода из функции
int *fill_ones(int *m, int size)
{
    int *p = m;
    for (int i = 0; i < size; ++i)
        m[i] = 1;
    return p;
}

// Заполнение массива случайными значениями (исп. в след.функции)
int *fill_rand(int *arr, size_t size)
{
    srand(time(nullptr));
    for (int i = 0; i < size; i++)
        arr[i] = rand();
    return arr;
}
// Печать массива
// Сделать тест на утечку
void print_rand(int size)
{
    int *m = fill_rand(new int[size], size);
    for (int i = 0; i < size; ++i)
        std::cout << std::setw(12) << m[i];
    std::cout << std::endl;
    delete[] m;
}

int main()
{
    {
        std::cout << "================================" << std::endl;
        std::cout << "                                " << std::endl;
        std::cout << "TEST 1: overflow" << std::endl;
        std::vector<int> first = {1, 2, 3, 4, 5};
        std::vector<int> second = {1, 2, 3};
        divide(first, second);
        std::cout << "                                " << std::endl;
        std::cout << "================================" << std::endl;
    }
    {
        std::cout << "================================" << std::endl;
        std::cout << "                                " << std::endl;
        std::cout << "TEST 2: overflow data type" << std::endl;
        std::vector<int> first = {std::numeric_limits<int>::max(), std::numeric_limits<int>::max(), std::numeric_limits<int>::max()};
        std::vector<int> second = {2, 3, 4};
        multiply(first, second);
        std::cout << "                                " << std::endl;
        std::cout << "================================" << std::endl;
    }
    {
        std::cout << "================================" << std::endl;
        std::cout << "                                " << std::endl;
        std::cout << "TEST 3: use after exit" << std::endl;
        int size = 10;
        int *p = new int[size];
        fill_ones(p, size);
        std::cout << "Value at p[0]: " << p[0] << std::endl;
        std::cout << "                                " << std::endl;
        std::cout << "================================" << std::endl;
        delete[] p;
    }
    {
        std::cout << "================================" << std::endl;
        std::cout << "TEST 4: memory leak" << std::endl;
        print_rand(5);
        std::cout << "                                " << std::endl;
        std::cout << "================================" << std::endl;
    }
    return 0;
}
