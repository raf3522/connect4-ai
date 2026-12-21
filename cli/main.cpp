#include "../core/board.hpp"
#include "../core/ai.hpp"
#include <iostream>
using namespace std;

void paintBoard(const Board &board);

int main() {

    Board board;
    GameAi ai(aiLevel::MINIMAX);
    while(board.getNowState() == gameState::PLAY){

        boardState np = board.getNowPlayer();
        cout << "現在の状態です．\n";
        paintBoard(board);

        int col;
        if(np == boardState::PLAYER1) {
            cout << "Player1のターンです．\n";
            cout << "何列目に落としますか？(0~6)\n";
            cin >> col;
        }else {
            cout << "AIのターンです．\n";
            col = ai.thinking(board);
            cout << "AIは" << col <<"列に置きました．\n";
        }

        if(!board.fallPiece(col)) cout << "その列にはおけません．\n";
    }

    paintBoard(board);
    gameState gs = board.getNowState();
    if(gs == gameState::DRAW) cout << "Draw\n";
    else if(gs == gameState::P1WIN) cout << "Player1 Win!\n";
    else if(gs == gameState::P2WIN) cout << "Player2 Win!\n";
}

void paintBoard(const Board &board) {

    for(int i = Row - 1; i >= 0; i--){
        for(int j = 0; j < Col; j++){
            boardState bs = board.getPiece(i, j);
            if(bs == boardState::EMPTY) cout << '0';
            else if(bs == boardState::PLAYER1) cout << '1';
            else if(bs == boardState::PLAYER2) cout << '2';
        }
        cout << endl;
    }
    cout << endl;
}