#include "ai.hpp"
#include <random>
#include <vector>
using namespace std;

GameAi::GameAi(aiLevel l) {
 
    random_device rd;
    mt.seed(rd());
    Lvl = l;
}

GameAi::GameAi(aiLevel l, int d) {
 
    random_device rd;
    mt.seed(rd());
    Lvl = l;
    depth = d;
}

int GameAi::thinking(const Board &board) {

    if(Lvl == aiLevel::RANDOM) return random(board);
    else if(Lvl == aiLevel::GREEDY) return greedy(board);
    else if(Lvl == aiLevel::MINIMAX) return minimax(board);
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

int scoringLen(boardState piece[4], boardState np) {

    int s = 0;
    //自分の連結評価
    bool len3 = (piece[0] == np && piece[1] == np && piece[2] == np && piece[3] == boardState::EMPTY);
    len3 = len3 || (piece[0] == boardState::EMPTY && piece[1] == np && piece[2] == np && piece[3] == np);
    bool len2 = (piece[0] == np && piece[1] == np && piece[2] == boardState::EMPTY && piece[3] == boardState::EMPTY);
    len2 = len2 || (piece[0] == np && piece[1] == boardState::EMPTY && piece[2] == boardState::EMPTY && piece[3] == np);
    len2 = len2 || (piece[0] == boardState::EMPTY && piece[1] == boardState::EMPTY && piece[2] == np && piece[3] == np);
    if(len3) {
        s += 10;
    }else if(len2) {
        s += 3;
    }

    //敵側の連結評価
    boardState ep;
    if(np == boardState::PLAYER1) ep = boardState::PLAYER2;
    else ep = boardState::PLAYER1;
    bool len3_enemy = (piece[0] == ep && piece[1] == ep && piece[2] == ep && piece[3] == boardState::EMPTY);
    len3_enemy = len3_enemy || (piece[0] == boardState::EMPTY && piece[1] == ep && piece[2] == ep && piece[3] == ep);
    bool len2_enemy = (piece[0] == ep && piece[1] == ep && piece[2] == boardState::EMPTY && piece[3] == boardState::EMPTY);
    len2_enemy = len2_enemy || (piece[0] == ep && piece[1] == boardState::EMPTY && piece[2] == boardState::EMPTY && piece[3] == ep);
    len2_enemy = len2_enemy || (piece[0] == boardState::EMPTY && piece[1] == boardState::EMPTY && piece[2] == ep && piece[3] == ep);
    if(len3_enemy) {
        s -= 10;
    }else if(len2_enemy) {
        s -= 3;
    }

    return s;
}

int GameAi::scoringBoard(const Board &board, boardState playerNumber) {

    int score = 0;
    //勝敗がついているなら巨大な数字
    if((board.getNowState() == gameState::P1WIN) && (playerNumber == boardState::PLAYER1)) score += 10000;
    else if((board.getNowState() == gameState::P2WIN) && (playerNumber == boardState::PLAYER2)) score += 10000;
    else if((board.getNowState() == gameState::P1WIN) && (playerNumber == boardState::PLAYER2)) score -= 10000;
    else if((board.getNowState() == gameState::P2WIN) && (playerNumber == boardState::PLAYER1)) score -= 10000;

    //行の連結評価
    for(int i = 0; i < Row; i++) {
        for(int j = 0; j < 4; j++) {
            boardState p[4] = {
                board.getPiece(i, j),
                board.getPiece(i, j + 1),
                board.getPiece(i, j + 2),
                board.getPiece(i, j + 3)
            };
            score += scoringLen(p, playerNumber);
        }
    }
    //列の連結評価
    for(int j = 0; j < Col; j++) {
        for(int i = 0; i < 3; i++) {
            boardState p[4] = {
                board.getPiece(i, j),
                board.getPiece(i + 1, j),
                board.getPiece(i + 2, j),
                board.getPiece(i + 3, j)
            };
            score += scoringLen(p, playerNumber);
        }
    }
    //右斜めの連結評価
    for(int i = 0; i < Row - 3; i++) {
        for(int j = 0; j < Col - 3; j++) {
            boardState p[4];
            for(int d = 0; d < 4; d++) p[d] = board.getPiece(i + d, j + d);
            score += scoringLen(p, playerNumber);
        }
    }
    //左斜めの連結評価
    for(int i = 0; i < Row - 3; i++) {
        for(int j = Col - 1; j >= 3; j--) {
            boardState p[4];
            for(int d = 0; d < 4; d++) p[d] = board.getPiece(i + d, j - d);
            score += scoringLen(p, playerNumber);
        }
    }

    boardState np = board.getNowPlayer();
    for(int i = 0; i < Row; i++) {
        for(int j = Col / 2; j <= (Col / 2) + 1; j++) {
            if((np == boardState::PLAYER1 && board.getPiece(i, j) == boardState::PLAYER1) || (np == boardState::PLAYER2 && board.getPiece(i, j) == boardState::PLAYER2)) score += 3;
            else if((np == boardState::PLAYER1 && board.getPiece(i, j) == boardState::PLAYER2) || (np == boardState::PLAYER1 && board.getPiece(i, j) == boardState::PLAYER2)) score -= 3;
        }
    }

    return score;
}

int GameAi::scoreDepth(const Board &board, boardState playerNumber, int d) {

    if(d == 0 || board.getNowState() != gameState::PLAY) return scoringBoard(board, playerNumber); //任意の深さに到達かゲーム状態が終了しているのなら現状のボードを点数計算し返す．
    boardState np = board.getNowPlayer();
    vector<pair<Board, int>> nextBoard; //次選択できる盤面を保存
    for(int i = 0; i < Col; i++) {
        if(board.checkFall(i)) {
            Board nb = board;
            nb.fallPiece(i);
            nextBoard.push_back({nb, i});
        }
    }

    if(nextBoard.empty()) return -1; //おけないのならエラー

    int score;
    if(playerNumber == np) score = -1e9;
    else score = 1e9;
    int col = -1;
    for(auto nb : nextBoard) {
        int s = scoreDepth(nb.first, playerNumber, d - 1);
        if((np == playerNumber && s >= score) || (np != playerNumber && s <= score)) {
            score = s;
            col = nb.second;
        }
    }
    return score;
}

int GameAi::minimax(const Board &board) {

    vector<pair<Board, int>> nextBoard;
    //落とせる列をすべて保存.
    for(int i = 0; i < Col; i++) {
        if(board.checkFall(i)) {
            Board nb = board;
            nb.fallPiece(i);
            nextBoard.push_back({nb, i});
        }
    } 

    if(nextBoard.empty()) return -1;
    
    int score = -1e9;
    int col = -1;
    boardState pn = board.getNowPlayer();
    for(auto nb : nextBoard) {
        int s = scoreDepth(nb.first, pn, depth - 1);
        if(s > score) {
            score = s;
            col = nb.second;
        }
    }
    return col;
}