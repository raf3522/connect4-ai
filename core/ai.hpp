#pragma once
#include "board.hpp"
#include <random>

class GameAi {

    private:
        std::mt19937 mt;

    public:
        GameAi();
        int random(Board board); //ランダムに選択
};