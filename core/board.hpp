#pragma once
#include <vector>

enum boardState{EMPTY, PLAYER1, PLAYER2}; //各行列1マスごとの状態管理，手番管理に利用．
enum gameState{PLAY, P1WIN, P2WIN, DRAW}; //ゲーム状態を管理に利用
const static int Row = 6, Col = 7; //6行，7列の盤面

class Board{

    private:
        std::vector<std::vector<boardState>> board;
        int cntPiece;//引き分け判定の為に利用
        boardState nowPlayer; //手番のプレイヤー
        std::vector<int> colStack; //各列何個積まれているか
        gameState nowGameState;
        bool checkWin(int row, int col); //勝利判定

    public:
        Board();
        bool fallPiece(int col); //おけない場合はfalse返す
        bool checkFall(int col)const; //実際には置かず判定のみ行う
        boardState getPiece(int row, int col)const; //特定の位置の状態を確認
        gameState getNowState()const; //現在のゲーム状態の確認
        boardState getNowPlayer()const; //手番のプレイヤーを確認
        int getColStack(int col)const;
};