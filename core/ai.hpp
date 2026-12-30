#pragma once
#include "board.hpp"
#include <random>

enum AiMode{RANDOM, GREEDY, MINIMAX, ALPHABETA};

class GameAi {

    private:
        std::mt19937 mt;
        AiMode mode;
        int depth = 4; //ミニマックス法で探索する深さの決定に利用
        int random(const Board &board); //ランダムに選択
        int greedy(const Board &board); //1手先の最善手を選択
        int minimax(const Board &board); //ミニマックス法で選択
        int alphaBeta(const Board &board); //αβ枝刈りで選択
        int scoringBoard(const Board &board, boardState playerNumber); //渡された盤面に点数をつける
        int scoreDepth(const Board &board, boardState playerNumber, int d); //決められた深さまで探索
        int scoreDepthAB(const Board &board, boardState playerNumber, int d, int alpha, int beta); //枝刈りする探索

    public:
        GameAi(AiMode l);
        GameAi(AiMode l, int d);
        int thinking(const Board &board); //上記の思考法からいずれかを呼び出す
};