#include "header.hpp"
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <random>
#include <iterator>
#include <conio.h>
#include <climits>
#include <limits>
#include <thread> // std::this_thread::sleep_for
#include <chrono> // std::chrono::milliseconds
using namespace std;

HANDLE console;

Lab::Lab() : i0(1), j0(1) {
    system("cls");
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    if (neighbs.size() > 0) {
        neighbs.clear();
    }
    if (bungs.size() > 0) {
        bungs.clear();
    }
    if (Exit.size() > 0) {
        Exit.clear();
    }
    if (exit.size() > 0) {
        exit.clear();
    }
    if (deadends.size() > 0) {
        deadends.clear();
    }
    if (Arr.size() > 0) {
        Arr.clear();
    }
    cout << "Enter number of rows (>= 4) and columns (>= 4) of a labyrinth: ";
    cin >> rows >> cols;
    while (rows < 4 || cols < 4 || rows >= INT_MAX || cols >= INT_MAX) {
        cout << "Enter again: ";
        cin >> rows >> cols;
    }
    i_fin = (rows - 1), j_fin = (cols - 2);
    n = rows > cols ? (rows / 4) : (cols / 4);
    cout << "Managment:\n";
    cout << "- enter 'W' to move up\n";
    cout << "- enter 'A' to move left\n";
    cout << "- enter 'S' to move down\n";
    cout << "- enter 'D' to move right\n";
    cout << "- enter 'Esc' to cancel the game\n";
    cout << "- enter 'R' to regenerate the labyrinth\n\n";

    Arr.resize(rows, vector<char>(cols, '#'));
    Arr[i0][j0] = '&';
    // выход; нельзя ходить по диагонали, запоминаю соседей текущего положения, сохраняю в доп set, по ним далее нельзя ходить, далее запоминаю так же остальных соседей последующих положений
    std::random_device rd;
    std::mt19937 gen(rd());
    //unordered_set<char*> ::iterator it = Exit.begin();
    discrete_distribution<int> dist({ 1, 1, 1, 1 });  // против часовой, начиная с направления вниз
    int direct = dist(gen) + 1;
    double w1 = 1, w2 = 1, w3 = 1, w4 = 1;
    int i = 0;
    bool fl_1 = false, fl_2 = false, fl_3 = false, fl_4 = false;
    int j = 0;
    Exit.insert(&Arr[i0][j0]);
    exit.push_back({ i0, j0 });
    while (true) {
        w1 = 1, w2 = 1, w3 = 1, w4 = 1;
        fl_1 = false, fl_2 = false, fl_3 = false, fl_4 = false;
        i_t = i;
        j_t = j;
        if ((i + i0 + 1 == i_fin && j + j0 == j_fin) || (i + i0 == i_fin && j + j0 + 1 == j_fin) || (i + i0 - 1 == i_fin && j + j0 == j_fin) || (i + i0 == i_fin && j + j0 - 1 == j_fin)) {
            Exit.insert(&Arr[i_fin][j_fin]);
            exit.push_back({ i_fin, j_fin });
            Arr[i_fin][j_fin] = ' ';
            break;
        }
        if (neighbs.count(&Arr[i + i0 + 1][j + j0]) || bungs.count(&Arr[i + i0 + 1][j + j0]) || Exit.count(&Arr[i + i0 + 1][j + j0]) || i + i0 + 1 == rows - 1)
            fl_1 = true;
        if (neighbs.count(&Arr[i + i0][j + j0 + 1]) || bungs.count(&Arr[i + i0][j + j0 + 1]) || Exit.count(&Arr[i + i0][j + j0 + 1]) || j + j0 + 1 == cols - 1)
            fl_2 = true;
        if (neighbs.count(&Arr[i + i0 - 1][j + j0]) || bungs.count(&Arr[i + i0 - 1][j + j0]) || Exit.count(&Arr[i + i0 - 1][j + j0]) || i + i0 - 1 == 0)
            fl_3 = true;
        if (neighbs.count(&Arr[i + i0][j + j0 - 1]) || bungs.count(&Arr[i + i0][j + j0 - 1]) || Exit.count(&Arr[i + i0][j + j0 - 1]) || j + j0 - 1 == 0)
            fl_4 = true;
        if (fl_1 && fl_2 && fl_3 && fl_4) {
            bungs.insert(&Arr[i + i0][j + j0]);
            Arr[i + i0][j + j0] = '#';
            Exit.erase(Exit.find(&Arr[i + i0][j + j0]));
            exit.pop_back();
            i = (exit[exit.size() - 1]).first;
            j = (exit[exit.size() - 1]).second;
            if (!Exit.count(&Arr[i][j + 1]) && !bungs.count(&Arr[i][j + 1]))
                neighbs.erase(neighbs.find(&Arr[i][j + 1]));
            if (!Exit.count(&Arr[i][j - 1]) && !bungs.count(&Arr[i][j - 1]))
                neighbs.erase(neighbs.find(&Arr[i][j - 1]));
            if (!Exit.count(&Arr[i + 1][j]) && !bungs.count(&Arr[i + 1][j]))
                neighbs.erase(neighbs.find(&Arr[i + 1][j]));
            if (!Exit.count(&Arr[i - 1][j]) && !bungs.count(&Arr[i - 1][j]))
                neighbs.erase(neighbs.find(&Arr[i - 1][j]));
            j -= j0; i -= i0;
            continue;
        }
        if (fl_1) w1 = 0;
        if (fl_2) w2 = 0;
        if (fl_3) w3 = 0;
        if (fl_4) w4 = 0;
        discrete_distribution<int> dist({ w1, w2, w3, w4 });
        direct = dist(gen) + 1;
        switch (direct) {
        case 1: { i++; break; }
        case 2: { j++; break; }
        case 3: { i--; break; }
        case 4: { j--; break; }
        }
        Exit.insert(&Arr[i + i0][j + j0]);
        exit.push_back({ i + i0, j + j0 });
        Arr[i + i0][j + j0] = '0';
        //neighbs.insert(&Arr[i_t + i0][j_t + j0]);
        if (&Arr[i_t + i0][j_t + j0 + 1] != &Arr[i + i0][j + j0] && !Exit.count(&Arr[i_t + i0][j_t + j0 + 1]))
            neighbs.insert(&Arr[i_t + i0][j_t + j0 + 1]);
        if (&Arr[i_t + i0][j_t + j0 - 1] != &Arr[i + i0][j + j0] && !Exit.count(&Arr[i_t + i0][j_t + j0 - 1]))
            neighbs.insert(&Arr[i_t + i0][j_t + j0 - 1]);
        if (&Arr[i_t + i0 + 1][j_t + j0] != &Arr[i + i0][j + j0] && !Exit.count(&Arr[i_t + i0 + 1][j_t + j0]))
            neighbs.insert(&Arr[i_t + i0 + 1][j_t + j0]);
        if (&Arr[i_t + i0 - 1][j_t + j0] != &Arr[i + i0][j + j0] && !Exit.count(&Arr[i_t + i0 - 1][j_t + j0]))
            neighbs.insert(&Arr[i_t + i0 - 1][j_t + j0]);
    }
    //print_arr();
    //
    // тупики
    size_t exitlen = exit.size();
    int n_br = static_cast<int>(exitlen) / n;
    if (static_cast<size_t>(n_br) < exitlen) {
        int r = 0;
        uniform_int_distribution<int> dist1(exitlen, (exitlen) * 4);  // размер пути тупика
        int S = dist1(gen);
        for (size_t i_exit = n; i_exit < exitlen - n - 2; i_exit += 2 * n) {
            i = (exit[i_exit]).first - i0;
            j = (exit[i_exit]).second - j0;
            S = dist1(gen);
            r = 0;
            deadends.insert(&Arr[i + i0][j + j0]);
            while (r <= S) {
                w1 = 1, w2 = 1, w3 = 1, w4 = 1;
                fl_1 = false, fl_2 = false, fl_3 = false, fl_4 = false;
                i_t = i;
                j_t = j;
                if (/*neighbs.count(&Arr[i + i0 + 1][j + j0]) || */ deadends.count(&Arr[i + i0 + 1][j + j0]) || Exit.count(&Arr[i + i0 + 1][j + j0]) || i + i0 + 1 == rows - 1)
                    fl_1 = true;
                if (/*neighbs.count(&Arr[i + i0][j + j0 + 1]) || */deadends.count(&Arr[i + i0][j + j0 + 1]) || Exit.count(&Arr[i + i0][j + j0 + 1]) || j + j0 + 1 == cols - 1)
                    fl_2 = true;
                if (/*neighbs.count(&Arr[i + i0 - 1][j + j0]) || */deadends.count(&Arr[i + i0 - 1][j + j0]) || Exit.count(&Arr[i + i0 - 1][j + j0]) || i + i0 - 1 == 0)
                    fl_3 = true;
                if (/*neighbs.count(&Arr[i + i0][j + j0 - 1]) || */deadends.count(&Arr[i + i0][j + j0 - 1]) || Exit.count(&Arr[i + i0][j + j0 - 1]) || j + j0 - 1 == 0)
                    fl_4 = true;
                if (fl_1 && fl_2 && fl_3 && fl_4) {
                    Arr[i + i0][j + j0] = '#';
                    break;
                }
                if (fl_1) w1 = 0;
                if (fl_2) w2 = 0;
                if (fl_3) w3 = 0;
                if (fl_4) w4 = 0;
                discrete_distribution<int> dist({ w1, w2, w3, w4 });
                direct = dist(gen) + 1;
                switch (direct) {
                case 1: { i++; break; }
                case 2: { j++; break; }
                case 3: { i--; break; }
                case 4: { j--; break; }
                }
                deadends.insert(&Arr[i + i0][j + j0]);
                if (&Arr[i_t + i0][j_t + j0 + 1] != &Arr[i + i0][j + j0] && !deadends.count(&Arr[i_t + i0][j_t + j0 + 1]))
                    deadends.insert(&Arr[i_t + i0][j_t + j0 + 1]);
                if (&Arr[i_t + i0][j_t + j0 - 1] != &Arr[i + i0][j + j0] && !deadends.count(&Arr[i_t + i0][j_t + j0 - 1]))
                    deadends.insert(&Arr[i_t + i0][j_t + j0 - 1]);
                if (&Arr[i_t + i0 + 1][j_t + j0] != &Arr[i + i0][j + j0] && !deadends.count(&Arr[i_t + i0 + 1][j_t + j0]))
                    deadends.insert(&Arr[i_t + i0 + 1][j_t + j0]);
                if (&Arr[i_t + i0 - 1][j_t + j0] != &Arr[i + i0][j + j0] && !deadends.count(&Arr[i_t + i0 - 1][j_t + j0]))
                    deadends.insert(&Arr[i_t + i0 - 1][j_t + j0]);
                Arr[i + i0][j + j0] = '0';
                r++;
            }
        }
    }

    //print_arr();
    //cout << "\n";
    /*for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            if (Arr[i][j] == '0' && Arr[i + 1][j] == '0' && Arr[i - 1][j] == '0' && Arr[i][j + 1] == '0' &&
                Arr[i][j - 1] == '0' && Arr[i + 1][j + 1] == '0' && Arr[i + 1][j - 1] == '0' &&
                Arr[i - 1][j - 1] == '0' && Arr[i - 1][j + 1] == '0')
            {
                Arr[i][j] = '#';
            }
        }
    } */
    print_arr();
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    curs_row = getTopLabRow();
    del = rows + 1;
    curs_row = curs_row - del;
}

int Lab::getTopLabRow() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(console, &csbi)) {
        return csbi.dwCursorPosition.Y;
    }
    return 0;
}

void Lab::setCursor(int x, int y) {
    COORD coord = { short(x), short(y) };
    SetConsoleCursorPosition(console, coord);
}

pair<bool, bool> Lab::game() {
    int key;
    i_t = 0, j_t = 0, pers_row = i0, pers_col = j0;
    bool fl_r = false, fl_esc = false, fl = false;
    setCursor(2 * j0, curs_row + i0);
    cout << "\033[32m&\033[0m"; // зеленый
    while (true) {
        if (pers_row == i_fin && pers_col == j_fin) {
            setCursor(0, curs_row + rows + 1);
            return { fl_r, fl_esc };
        }
        i_t = pers_row;
        j_t = pers_col;
        fl = false;
        fl_r = false;
        fl_esc = false;
        if (_kbhit()) {
            key = _getch();
            switch (key) {
            case 119: case int('W') : case int('ц') : case int('Ц') : { pers_row--; break; } // w
            case 97: case int('A') : case int('ф') : case int('Ф') : { pers_col--; break; } // a
            case 115: case int('S') : case int('ы') : case int('Ы') : { pers_row++; break; } // s
            case 100: case int('D') : case int('в') : case int('В') : { pers_col++; break; } // d
            case 114: case int('R') : case int('к') : case int('К') : { fl_r = true; break; } // r
            case 27: { fl_esc = true; break; }  //esc
            default: {fl = true; break; }
            }
            if (pers_row < 0 || pers_row >= rows || pers_col < 0 || pers_col >= cols) {
                pers_row = i_t;
                pers_col = j_t;
                continue;
            }
            if (fl_r || fl_esc) { setCursor(0, curs_row + del); break; }
            if (fl) continue;
            std::thread Parallel(&Lab::parallel, this);
            Parallel.join();
            setCursor(0, curs_row + del);
        }
    }
    return { fl_r, fl_esc };
}

void Lab::parallel() {
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
    std::lock_guard<std::mutex> lock(mtx);
    if (Arr[pers_row][pers_col] == '0' || Arr[pers_row][pers_col] == ' ') {
        Arr[i_t][j_t] = '0';
        Arr[pers_row][pers_col] = '&';
        setCursor(j_t * 2, curs_row + i_t);
        cout << Arr[i_t][j_t];
        setCursor(pers_col * 2, curs_row + pers_row);
        cout << "\033[32m&\033[0m"; // зеленый
    }
    else {
        pers_row = i_t;
        pers_col = j_t;
    }
}

void Lab::print_arr() {
    for (unsigned int i = 0; i < Arr.size(); i++) {
        for (unsigned int j = 0; j < Arr[i].size(); j++) {
            if (j == Arr[i].size() - 1) {
                cout << Arr[i][j] << "\n";
            }
            else {
                cout << Arr[i][j] << " ";
            }
        }
    }
    cout << "\n";
}