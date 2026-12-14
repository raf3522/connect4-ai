#include "../core/board.hpp"
#include "../core/ai.hpp"
#include <iostream>
#include <vector>
using namespace std;

void printAiLevel(aiLevel l) {

    if(l == aiLevel::RANDOM) cout << "RandomAi: ";
    else if(l == aiLevel::GREEDY) cout << "GreedyAi: ";
    else if(l == aiLevel::MINIMAX) cout << "MinimaxAi: ";
    else if(l == aiLevel::ALPHABETA) cout << "AlphaBetaAi: ";
}

void test(int N, aiLevel l1, aiLevel l2) {

    int n = N;
    vector<int> rep(3, 0);
    GameAi ai1(l1), ai2(l2);
    while(n--) {
        Board board;
        while(board.getNowState() == gameState::PLAY){
            boardState np = board.getNowPlayer();
            int col;
            if(np == boardState::PLAYER1) col = ai1.thinking(board);
            else col = ai2.thinking(board);
            if(!board.fallPiece(col)) {
                cout << "error";
                return;
            }
        }
        gameState gs = board.getNowState();
        if(gs == gameState::DRAW) rep[0]++;
        else if(gs == gameState::P1WIN) rep[1]++;
        else if(gs == gameState::P2WIN) rep[2]++;
    }
    n = N;
    while(n--) {
        Board board;
        while(board.getNowState() == gameState::PLAY){
            boardState np = board.getNowPlayer();
            int col;
            if(np == boardState::PLAYER1) col = ai2.thinking(board);
            else col = ai1.thinking(board);
            if(!board.fallPiece(col)) {
                cout << "error" << endl;
                return;
            }
        }
        gameState gs = board.getNowState();
        if(gs == gameState::DRAW) rep[0]++;
        else if(gs == gameState::P1WIN) rep[2]++;
        else if(gs == gameState::P2WIN) rep[1]++;
    }
    cout << "Draw: " << rep[0] << '(' << rep[0] / (double)(N * 2) << ')' << endl;
    printAiLevel(l1);
    cout << rep[1] << '(' << rep[1] / (double)(N * 2) << ')'<< endl;
    printAiLevel(l2);  
    cout << rep[2] << '(' << rep[2] / (double)(N * 2) << ')'<< endl;
};

int main() {

    int N = 5000;
    test(N, aiLevel::GREEDY, aiLevel::RANDOM);
}
