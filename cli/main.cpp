#include "../core/board.hpp"
#include <iostream>
using namespace std;

void paintBoard(Board board);

int main() {

    Board board;
    while(board.getNowState() == gameState::PLAY){

        boardState np = board.getNowPlayer();
        if(np == boardState::PLAYER1) cout << "Player1のターンです．\n";
        else cout << "Player2のターンです．\n";

        cout << "現在の状態です．\n";
        paintBoard(board);
        cout << "何列目に落としますか？\n";
        int col; cin >> col;
        if(!board.fallPiece(col)) cout << "その列にはおけません．\n";
    }

    paintBoard(board);
    gameState gs = board.getNowState();
    if(gs == gameState::DRAW) cout << "Draw\n";
    else if(gs == gameState::P1WIN) cout << "Player1 Win!\n";
    else if(gs == gameState::P2WIN) cout << "Player2 Win!\n";
}

void paintBoard(Board board) {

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