#pragma once
#include "board.hpp"
#include <random>

enum aiLevel{RANDOM, GREEDY, MINIMAX, ALPHABETA};

class GameAi {

    private:
        std::mt19937 mt;
        aiLevel Lvl;
        int random(const Board &board); //ランダムに選択
        int greedy(const Board &board); //1手先の最善手を選択
        int minimax(const Board &board); //ミニマックス法で選択

    public:
        GameAi(aiLevel l);
        int thinking(const Board &board); //レベルに応じて上記の思考法からいずれかを呼び出す
};