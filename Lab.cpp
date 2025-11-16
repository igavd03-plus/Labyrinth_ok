#include <iostream>
#include <queue>
#include <vector>
#include <sstream>
#include <string>
#include <random>
#include <unordered_set>
#include <unordered_map>
#include <iterator>
#include <conio.h>
#include <climits>
#include <limits>
#include <windows.h>
#include <thread> // std::this_thread::sleep_for
#include <chrono> // std::chrono::milliseconds
#include <mutex>
using namespace std;

//
class Lab
{
private:
    std::mutex mtx;
    int i0;
    int j0;
    int i_t;
    int j_t;
    int i_fin;
    int j_fin;
    int rows;
    int cols;
    vector<vector<char>> Arr;
    unordered_set <char*> neighbs;
    unordered_set <char*> bungs;
    unordered_set <char*> Exit;
    vector<pair<int, int>> exit;
    unordered_set <char*> deadends;
    HANDLE console;
    int curs_row;
    int pers_row;
    int pers_col;

public:
    Lab() : i0(1), j0(1) {
        console = GetStdHandle(STD_OUTPUT_HANDLE);
        system("cls");
        setCursor(0, 0);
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
        cout << "Enter number of rows (>= 3) and columns (>= 3) of a labyrinth: ";
        cin >> rows >> cols;
        while (rows < 3 || cols < 3 || rows >= INT_MAX || cols >= INT_MAX) {
            cout << "Enter again: ";
            cin >> rows >> cols;
        }
        i_fin = (rows - 1), j_fin = (cols - 2);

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
        discrete_distribution<int> dist({1, 1, 1, 1});  // против часовой, начиная с направления вниз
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
            exit.push_back({i + i0, j + j0});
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

        // тупики
        size_t exitlen = exit.size();
        int n = rows > cols ? (rows / 4) : (cols / 4), n_br = static_cast<int>(exitlen) / n; //, n_ibr = n_br - n;
        int r = 0;
        uniform_int_distribution<int> dist1(n_br/5 + 1, exitlen);  // размер пути тупика
        int S = dist1(gen); 
        if (exitlen > 2 * static_cast<size_t>(n)) {
            for (size_t i_exit = n; i_exit < exitlen - n - 2; i_exit += 3*n) {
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
                    if (fl_1 && fl_2 && fl_3 && fl_4)
                        break;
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
        
        curs_row = getTopLabRow();
        setCursor(0, curs_row);
        print_arr();
    }

    //
    int getTopLabRow() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(console, &csbi)) {
            return csbi.dwCursorPosition.Y;   
        }
        return 0;
    }
    void setCursor(int x, int y) {
        COORD coord = { short(x), short(y) };
        SetConsoleCursorPosition(console, coord);
    }

    pair<bool, bool> game() {
        int key;
        i_t = 0, j_t = 0, pers_row = i0, pers_col = j0;
        bool fl_r = false, fl_esc = false, fl = false;
        //setCursor(2*j0, curs_row + i0 - 1);
        while (true) {
            if (pers_row == i_fin && pers_col == j_fin) {
                setCursor(0, curs_row + rows);
                return { fl_r, fl_esc };
            }
            fl = false;
            i_t = pers_row;
            j_t = pers_col;
            if (_kbhit()) {
                fl_r = false;
                fl_esc = false;
                key = _getch();
                switch (key) {
                    case 119 : { pers_row--; break; } // w
                    case 97 : { pers_col--; break; } // a
                    case 115 : { pers_row++; break; } // s
                    case 100 : { pers_col++; break; } // d
                    case 114 : { fl_r = true; break; } // r
                    case 27: { fl_esc = true; break; }  //esc
                    default: {fl = true; }
                }
                if (fl_r || fl_esc) {
                    //setCursor(0, 0);
                    break;
                }
                if (fl) continue;
                std::thread Parallel(&Lab::parallel, this);
                Parallel.join();
                setCursor(0, curs_row + rows);
            }
        }
        return { fl_r, fl_esc };
    }

    void parallel() {
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        std::lock_guard<std::mutex> lock(mtx);
        if (Arr[pers_row][pers_col] == '0' || Arr[pers_row][pers_col] == ' ') {
            setCursor(pers_col * 2, curs_row + pers_row - 1);
            cout << '&';
            setCursor(j_t * 2, curs_row + i_t - 1);
            cout << '0';
            Arr[i_t][j_t] = '0';
            Arr[pers_row][pers_col] = '&';
        }
        else {
            pers_row = i_t;
            pers_col = j_t;
        }
    }
    //

    void print_arr() {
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
};

//

int main() {
    Lab labrnth;
    pair<bool, bool> res = labrnth.game();
    while (res.first || res.second) {
        if (res.first) {
            //system("cls");
            Lab labrnth1;
            res = labrnth1.game();
        }
        else if (res.second) {
            return 0;
        }
    }
    cout << "Congrats!";

    return 0;
}




/*

# # # # # # # # # # #
# & 0 0 0 # 0 0 0 0 #
# 0 0 0 0 # 0 0 0 0 #
# 0 0 0 0 # 0 0 0 0 #
# 0 0 0 0 0 0 0 0 0 #
# # # # 0 0 0 # # # #
# 0 0 0 0 0 0 0 0 0 #
# 0 0 0 0 # 0 # # # #
# 0 0 0 0 # # 0 # 0 #
# 0 0 0 0 # 0 # 0 0 #
# # # # # # # # #   #

*/