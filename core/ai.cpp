#include "ai.hpp"
#include <random>
#include <vector>
using namespace std;

GameAi::GameAi() {
 
    random_device rd;
    mt.seed(rd());
}

int GameAi::random(Board board){

    vector<int> canFall;
    //落とせる列はどこでいくつあるのか調べる
    for(int i = 0; i < Col; i++) if(board.checkFall(i)) canFall.push_back(i);
    int sz = canFall.size();
    if(sz == 0) return -1;

    //どこに落とすのかランダムに決定する
    uniform_int_distribution<int> dist(0, sz - 1);
    int value = dist(mt);
    return canFall[value];
}