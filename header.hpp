#pragma once
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <windows.h>
#include <mutex>

//
extern HANDLE console;

class Lab
{
private:
    std::mutex mtx;
    int del;  // нужен для getTopLabRow()
    int n;
    int i0;  // начальная строка пути
    int j0;  // начальный столбец пути
    int i_t;  // предыдущий i для проверок
    int j_t;  // предыдущий i для проверок
    int i_fin;  // конечная строка пути
    int j_fin;  // конечный столбец пути
    int rows;
    int cols;
    std::vector<std::vector<char>> Arr;  // карта лабиринта
    std::unordered_set <char*> neighbs;  // сюда записываются соседние ячейки у каждой ячейки пути
    std::unordered_set <char*> bungs;  // если рандомайзер направлений привел путь в тупик, ячейки тупика записываются сюда
    std::unordered_set <char*> Exit;  // сюда записываются ячейки пути 
    std::vector<std::pair<int, int>> exit;  // записываются ячейки пути по индексам
    std::unordered_set <char*> deadends; // сюда записываются пути "тупиков" и соседние ячейки каждой ячейки "тупика"
    int curs_row;  // нужен для getTopLabRow()
    int pers_row; // текущая строка амперсанта
    int pers_col; // текущий столбец амперсанта

public:
    Lab();
    int getTopLabRow();  // функция вывода номера последней строки консоли
    void setCursor(int x, int y);  // функция "поставить курсор на (x, y) позицию на консоли"
    std::pair<bool, bool> game();  // основная функция игры
    void parallel();  // функция распараллеливания потоков
    void print_arr();  // вывести лабиринт на экран
};

//

