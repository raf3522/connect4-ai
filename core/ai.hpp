#pragma once
#include "board.hpp"
#include <random>

class GameAi {

    private:
        std::mt19937 mt;

    public:
        GameAi();
        int random(Board board); //ランダムに選択
        int greedy(Board board); //1手先の最善手を選択
};