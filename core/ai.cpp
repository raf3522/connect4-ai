#include "ai.hpp"
#include <random>
#include <vector>
using namespace std;

GameAi::GameAi(AiMode l) {
 
    random_device rd;
    mt.seed(rd());
    mode = l;
}

GameAi::GameAi(AiMode l, int d) {
 
    random_device rd;
    mt.seed(rd());
    mode = l;
    depth = d;
}

int GameAi::thinking(const Board &board) {

    if(mode == AiMode::RANDOM) return random(board);
    else if(mode == AiMode::GREEDY) return greedy(board);
    else if(mode == AiMode::MINIMAX) return minimax(board);
    else if(mode == AiMode::ALPHABETA) return alphaBeta(board);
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

int scoringLen(boardState piece[4], boardState pn) {

    int cntMy = 0, cntEnemy = 0, cntEmp = 0;   
    for(int i = 0; i < 4; i++) {
        if(piece[i] == pn) cntMy++;
        else if(piece[i] == boardState::EMPTY) cntEmp++;
        else cntEnemy++;
    }

    //自分に有利なら加点，不利なら減点
    if(cntMy == 3 && cntEmp == 1) return 10;
    else if(cntMy == 2 && cntEmp == 2) return 3;
    else if(cntEnemy == 3 && cntEmp == 1) return -10;
    else if(cntEnemy ==2 && cntEmp == 2) return -3;
    else return 0;
}

int GameAi::scoringBoard(const Board &board, boardState playerNumber) {

    int score = 0;
    //勝敗がついているなら巨大な数字
    if((board.getNowState() == gameState::P1WIN) && (playerNumber == boardState::PLAYER1)) return 10000;
    else if((board.getNowState() == gameState::P2WIN) && (playerNumber == boardState::PLAYER2)) return 10000;
    else if((board.getNowState() == gameState::P1WIN) && (playerNumber == boardState::PLAYER2)) return -10000;
    else if((board.getNowState() == gameState::P2WIN) && (playerNumber == boardState::PLAYER1)) return -10000;
    else if(board.getNowState() == gameState::DRAW) return 0;

    //行の連結評価
    for(int i = 0; i < Row; i++) {
        for(int j = 0; j < Col - 3; j++) {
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
        for(int i = 0; i < Row - 3; i++) {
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

    //中央への評価を少しつよめる
    for(int i = 0; i < Row; i++) {
        boardState p = board.getPiece(i, Col / 2);
        if(p == playerNumber) score += 3;
        else if(p != boardState::EMPTY) score -= 3;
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
    for(auto nb : nextBoard) {
        int s = scoreDepth(nb.first, playerNumber, d - 1);
        if((np == playerNumber && s >= score) || (np != playerNumber && s <= score)) {
            score = s;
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
    vector<int> pickCol;
    boardState pn = board.getNowPlayer();
    for(auto nb : nextBoard) {
        int s = scoreDepth(nb.first, pn, depth - 1);
        if(s > score) {
            pickCol.clear();
            score = s;
            pickCol.push_back(nb.second);
        }else if(s == score) {
            pickCol.push_back(nb.second);
        }
    }

    int sz = pickCol.size();
    if(sz == 0) return -1;
    else {
        uniform_int_distribution<int> dist(0, sz - 1);
        int value = dist(mt);
        return pickCol[value]; 
    }      
}

int GameAi::scoreDepthAB(const Board &board, boardState playerNumber, int d, int alpha, int beta) {

    if(d == 0 || board.getNowState() != gameState::PLAY) return scoringBoard(board, playerNumber); //任意の深さに到達かゲーム状態が終了しているのなら現状のボードを点数計算し返す．
    boardState np = board.getNowPlayer();
    
    int score;
    if(playerNumber == np) score = -1e9;
    else score = 1e9;
    for(int i = 0; i < Col; i++) {
        Board nb = board;
        if(!nb.checkFall(i)) continue;
        nb.fallPiece(i);
        int s = scoreDepthAB(nb, playerNumber, d - 1, alpha, beta);
        if(np == playerNumber) {
            score = max(s, score);
            alpha = max(alpha, score);
        }else {
            score = min(s, score);
            beta = min(beta, score);
        }
        if(alpha > beta) break;
    }
    return score;    
}

int GameAi::alphaBeta(const Board &board) {

    int score = -1e9, alpha = -1e9, beta = 1e9;
    vector<int> pickCol;
    boardState pn = board.getNowPlayer();
    for(int i = 0; i < Col; i++) {
        if(!board.checkFall(i)) continue;
        Board nb = board;
        nb.fallPiece(i);
        int s = scoreDepthAB(nb, pn, depth - 1, alpha, beta);
        if(s > score) {
            pickCol.clear();
            score = s;
            alpha = max(alpha, score);
            pickCol.push_back(i);
        }else if(s == score) {
            pickCol.push_back(i);
        }
    }

    int sz = pickCol.size();
    if(sz == 0) return -1;
    else {
        uniform_int_distribution<int> dist(0, sz - 1);
        int value = dist(mt);
        return pickCol[value]; 
    } 
}