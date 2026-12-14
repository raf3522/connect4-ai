#include "ai.hpp"
#include <random>
#include <vector>
using namespace std;

GameAi::GameAi(aiLevel l) {
 
    random_device rd;
    mt.seed(rd());
    Lvl = l;
}

int GameAi::thinking(const Board &board) {

    if(Lvl == aiLevel::RANDOM) return random(board);
    else if(Lvl == aiLevel::GREEDY) return greedy(board);
    else return -1;
}

int GameAi::random(const Board &board){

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

int GameAi::greedy(const Board &board) {

    boardState nowP = board.getNowPlayer();
    vector<pair<Board, int>> nextBoard;
    //落とせる列をすべて保存，勝ち確定ならその列を即座に返す
    for(int i = 0; i < Col; i++) {
        if(board.checkFall(i)) {
            Board nb = board;
            nb.fallPiece(i);
            bool cw = (nowP == boardState::PLAYER1 && nb.getNowState() == gameState::P1WIN) || (nowP == boardState::PLAYER2 && nb.getNowState() == gameState::P2WIN);
            if(cw) return i;
            nextBoard.push_back({nb, i});
        }
    }

    int sz = nextBoard.size();
    if(sz == 0) return -1;

    vector<int> pickCol; //打っても安全な列のみを保存
    for(auto nb : nextBoard) {
        if(nb.first.getNowState() == gameState::DRAW) pickCol.push_back(nb.second);
        //1手打った後の盤面のうち，敵が勝利しうる盤面を選択肢から排除
        bool enemyWin = false, nbCanFall = false;
        for(int i = 0; i < Col; i++) {
            if(nb.first.checkFall(i)) {
                nbCanFall = true;
                Board nnb = nb.first;
                nnb.fallPiece(i);
                bool cw = (nowP == boardState::PLAYER1 && nnb.getNowState() == gameState::P2WIN) || (nowP == boardState::PLAYER2 && nnb.getNowState() == gameState::P1WIN);
                if(cw) enemyWin = true;
            }
        }
        if(!enemyWin && nbCanFall) pickCol.push_back(nb.second);
    }

    sz = pickCol.size();
    if(sz == 0) return random(board);
    else {
        uniform_int_distribution<int> dist(0, sz - 1);
        int value = dist(mt);
        return pickCol[value]; //安全な列の中からランダムに選択  
    }
}