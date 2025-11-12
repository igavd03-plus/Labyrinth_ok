#include <iostream>
#include <queue>
#include <vector>
#include <sstream>
#include <string>
#include <random>
#include <set>
#include <iterator>
#include <conio.h>
#include <climits>
#include <limits>
#include <windows.h>
using namespace std;

//
class Lab 
{
private:
  int i0;
  int j0;
  int i_fin;
  int j_fin; 
  int rows;
  int cols;
  vector<vector<char>> Arr;
  set <char*> neighbs;
  set <char*> bungs;
  set<char*> Exit;
  set <char*> deadends;
  HANDLE console;
  int curs_row;
  int pers_row;
  int pers_col;

public:
  Lab(): i0(1), j0(1), rows(2), cols(2), i_fin(rows - 1), j_fin(cols - 2), curs_row(0), pers_row(0), pers_col(0) {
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
    uniform_int_distribution<int> dist(1, 4);  // против часовой, начиная с направления вниз
    int direct = dist(gen);
    int i = 0, i_t = 0;
    int j = 0, j_t = 0;
    Exit.insert(&Arr[i0][j0]);
    neighbs.insert(&Arr[i0][j0]);
    while (i + i0 != i_fin && j + j0 != j_fin) {
      if ((neighbs.count(&Arr[i + i0 + 1][j + j0]) || bungs.count(&Arr[i + i0 + 1][j + j0]) || Exit.count(&Arr[i + i0 + 1][j + j0])) && 
        (neighbs.count(&Arr[i + i0][j + j0 + 1]) || bungs.count(&Arr[i + i0][j + j0 + 1]) || Exit.count(&Arr[i + i0][j + j0 + 1])) && 
        (neighbs.count(&Arr[i + i0][j + j0 - 1]) || bungs.count(&Arr[i + i0][j + j0 - 1]) || Exit.count(&Arr[i + i0][j + j0 - 1])) && 
        (neighbs.count(&Arr[i + i0 - 1][j + j0]) || bungs.count(&Arr[i + i0 - 1][j + j0]) || Exit.count(&Arr[i + i0 - 1][j + j0]))) 
      {
        bungs.insert(&Arr[i + i0][j + j0]);
        Arr[i + i0][j + j0] = '#';
        Exit.erase(Exit.begin());
        i = find_ind(Arr, *(Exit.begin())).first;
        j = find_ind(Arr, *(Exit.begin())).second;
        continue;
      }

      i_t = i;
      j_t = j;
      direct = dist(gen);
      switch (direct) {
        case 1: { i++; break; }
        case 2: { j++; break; }
        case 3: { i--; break; }
        case 4: { j--; break; }
      }
      if ((j + j0 == cols - 1 || j + j0 == 0 || i + i0 == 0 || i + i0 == rows - 1) && (i + i0 != i_fin && j + j0 + 1 != j_fin)) {
        i = i_fin - i0;
        j = j_fin - j0;
      }
      else if (!neighbs.count(&Arr[i + i0][j + j0]) && !bungs.count(&Arr[i + i0][j + j0]) && !Exit.count(&Arr[i + i0][j + j0])) {
        Exit.insert(&Arr[i + i0][j + j0]);
        Arr[i + i0][j + j0] = '0';
        //neighbs.insert(&Arr[i_t + i0][j_t + j0]);
        if (&Arr[i_t + i0][j_t + j0 + 1] != &Arr[i + i0][j + j0]) {
          neighbs.insert(&Arr[i_t + i0][j_t + j0 + 1]);
        }
        if (&Arr[i_t + i0][j_t + j0 - 1] != &Arr[i + i0][j + j0]) {
          neighbs.insert(&Arr[i_t + i0][j_t + j0 - 1]);
        }
        if (&Arr[i_t + i0 + 1][j_t + j0] != &Arr[i + i0][j + j0]) {
          neighbs.insert(&Arr[i_t + i0 + 1][j_t + j0]);
        }
        if (&Arr[i_t + i0 - 1][j_t + j0] != &Arr[i + i0][j + j0]) {
          neighbs.insert(&Arr[i_t + i0 - 1][j_t + j0]);
        }
      }
      else {
        i = i_fin - i0;
        j = j_fin - j0;
      }
    }
    Arr[i_fin][j_fin] = ' ';

    // тупики
    int n = rows > cols ? (rows / 3) : (cols / 3), n_br = Exit.size() / n; //, n_ibr = n_br - n;
    int r = 1;
    //bool fl = true;
    set<char*>:: iterator it = Exit.begin();
    uniform_int_distribution<int> dist1(n_br / 3 + 1, n_br + 1);  // размер пути тупика
    int S = dist1(gen);
    //uniform_int_distribution<int> dist1(n_ibr / 3 + 1, n_br + 1); 
    for (int i_exit = 0; i_exit < Exit.size() - 3; i_exit++) {
      if ((i_exit + 1) % n == 0) {
        //fl = true;
        it = Exit.begin();
        advance(it, i_exit);
        i = find_ind(Arr, *it).first;
        j = find_ind(Arr, *it).second;
        S = dist1(gen);
        r = 1;
        while (r <= S) {
          if ((Exit.count(&Arr[i + i0 + 1][j + j0]) || i + i0 + 1 == rows - 1 || deadends.count(&Arr[i + i0 + 1][j + j0])) &&
             (Exit.count(&Arr[i + i0][j + j0 + 1]) || j + j0 + 1 == cols - 1 || deadends.count(&Arr[i + i0][j + j0 + 1])) && 
             (Exit.count(&Arr[i + i0][j + j0 - 1]) || j + j0 - 1 == 0 || deadends.count(&Arr[i + i0][j + j0 - 1])) && 
             (Exit.count(&Arr[i + i0 - 1][j + j0]) || i + i0 - 1 == 0 || deadends.count(&Arr[i + i0 - 1][j + j0]))) 
          {
            //fl = false;
            break;
          }
          
          i_t = i;
          j_t = j;
          direct = dist(gen);
          switch (direct) {
            case 1: { i++; break; }
            case 2: { j++; break; }
            case 3: { i--; break; }
            case 4: { j--; break; }
          }
          if (j + j0 == cols - 1 || j + j0 == 0 || i + i0 == 0 || i + i0 == rows - 1) {
            i = i_fin - i0;
            j = j_fin - j0;
          }
          else if (!Exit.count(&Arr[i + i0][j + j0]) && !deadends.count(&Arr[i + i0][j + j0])) {
            deadends.insert(&Arr[i + i0][j + j0]);
            Arr[i + i0][j + j0] = '0';
          }
          else {
            i = i_fin - i0;
            j = j_fin - j0;
          }
        }
        /*
        if (fl) {
          switch (direct) {
            case 1: { 
              deadends.insert(&Arr[i + i0 - 1][j + j0]);
              deadends.insert(&Arr[i + i0][j + j0 + 1]);
              deadends.insert(&Arr[i + i0][j + j0 - 1]);
              break; 
            }
            case 2: { 
              deadends.insert(&Arr[i + i0 - 1][j + j0]);
              deadends.insert(&Arr[i + i0 + 1][j + j0]);
              deadends.insert(&Arr[i + i0][j + j0 + 1]);
              break;
            }
            case 3: { 
              deadends.insert(&Arr[i + i0 - 1][j + j0]);
              deadends.insert(&Arr[i + i0][j + j0 + 1]);
              deadends.insert(&Arr[i + i0][j + j0 - 1]);
              break; 
            }
            case 4: { 
              deadends.insert(&Arr[i + i0 - 1][j + j0]);
              deadends.insert(&Arr[i + i0 + 1][j + j0]);
              deadends.insert(&Arr[i + i0][j + j0 - 1]);
              break; 
            }
          } 
        } */
      }
    }

    curs_row = getLastLineNumber() + 1;
    print_arr();
  }
  //
  int getLastLineNumber() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(console, &csbi)) {
        return csbi.dwSize.Y - 1;
    }
  }
  void setCursor(int x, int y) {
    COORD coord = {short(x), short(y)};
    SetConsoleCursorPosition(console, coord);
  }
  //
  pair<bool, bool> game() {
    int key;
    int i_t = 0, j_t = 0, pers_row = i0, pers_col = j0;
    bool fl_r = false, fl_esc = false;
    while (pers_row != i_fin && pers_col != j_fin) {
      i_t = pers_row;
      j_t = pers_col;
      if(_kbhit()) {
        fl_r = false;
        fl_esc = false;
        key = getch();
        switch (key) {
          case int('w'): { pers_row--; break; }
          case int('a'): { pers_col--; break; }
          case int('s'): { pers_row++; break; }
          case int('d'): { pers_col++; break; }
          case int('r'): { fl_r = true; break; }
          case 27: { fl_esc = true; break; }  //esc
        }
        if (fl_r || fl_esc) {
          break;
        }
        if (Arr[pers_row][pers_col] == '0') {
          Arr[i_t][j_t] = '0';
          Arr[pers_row][pers_col] = '&';
          setCursor(pers_col * 2, curs_row + pers_row);
          cout << '&';
          setCursor(j_t * 2, curs_row + i_t);
          cout << '0';
          setCursor(0, curs_row + rows + 1);
        }
        else {
          pers_row = i_fin - i0;
          pers_col = j_fin - j0;
        }
      }
      Sleep(100);
    }
    return {fl_r, fl_esc};
  }
  //
  pair<int, int> find_ind(const vector<vector<char>>& matrix, const char* element_ptr) {
      const char* base_ptr = matrix.data()->data();
      ptrdiff_t offset = element_ptr - base_ptr;
      int row = offset / (cols);
      int col = offset % (cols);
      return {row, col};
  }

  void print_arr() {
    for (int i = 0; i < Arr.size(); i++) {
      for (int j = 0; j < Arr[i].size(); j++) {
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

int main () {
  Lab labrnth;
  pair<bool, bool> res = labrnth.game();
  while (res.first || res.second) {
    if (res.first) {
      system("cls");
      labrnth;
      res = labrnth.game();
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


// создание лабиринта рандомизацией (сделать функцию, использовать ее также в качестве регенерации лабиринта нажатием на клавишу), 
// вывод на экран, проверка на ошибки, вывод на экран туториала

// считывание ввода пользователя, создание функции перемещения по лабиринту (reprint массива с новым местоположением)
// конец прохождения лабиринта: либо начать заново, если тупик; либо нахождение выхода из лабиринта - конец программы


class Unit
{
private:
  Unit* left;
  Unit* right;
  Unit* up;
  Unit* down;
  Unit* down_left;
  Unit* down_right;
  Unit* up_left;
  Unit* up_right;
  char value;
public:
  Unit (char& val, Unit* left, Unit* right, Unit* up, Unit* down, Unit* down_left, Unit* down_right, Unit* up_left, Unit* up_right) : 
  value(val), left(left), right(right), up(up), down(down), down_left(down_left), down_right(down_right), up_left(up_left), up_right(up_right)
  {}



};
*/