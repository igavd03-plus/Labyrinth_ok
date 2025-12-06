#include "header.hpp"
#include <iostream>

using namespace std;

//
int main() {
    Lab labrnth;
    pair<bool, bool> res = labrnth.game();
    while (res.first || res.second) {
        if (res.first) {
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