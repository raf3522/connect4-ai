#include "board.hpp"
#include <vector>

using namespace std;

Board::Board(){

    board.assign(Row, vector<boardState>(Col, EMPTY));
    colStack.assign(Col, 0);
    cntPiece = 0;
    nowPlayer = boardState::PLAYER1;
    nowGameState = gameState::PLAY;
}

bool Board::fallPiece(int col){

    if(!checkFall(col)) return false; //おけるのか判定

    int row = colStack[col];

    board[row][col] = nowPlayer;
    colStack[col]++;
    cntPiece++;

    //勝利判定
    if(checkWin(row, col)) return true;
    else if(cntPiece == Row * Col) {
        nowGameState = gameState::DRAW;
        return true;
    }

    //手番交代
    if(nowPlayer == boardState::PLAYER1) nowPlayer = boardState::PLAYER2;
    else nowPlayer = boardState::PLAYER1;
    return true;
}

bool Board::checkFall(int col)const{

    if(nowGameState != gameState::PLAY) return false;
    if(col >= Col || col < 0) return false; 
    int row = colStack[col];
    if(row >= Row) return false;
    return true;
}

bool Board::checkWin(int row, int col){

    //行判定
    int lenRow = 1;
    for(int i = row - 1; i >= 0; i--){
        if(board[i][col] != nowPlayer) break;
        lenRow++;
    }

    //列判定
    int lenCol = 1;
     for(int j = col - 1; j >= 0; j--){
        if(board[row][j] != nowPlayer) break;
        lenCol++;
    }   
    for(int j = col + 1; j < Col; j++){
        if(board[row][j] != nowPlayer) break;
        lenCol++;
    }

    //右斜め判定
    int lenDiaR = 1;
    for(int d = 1; (row + d) < Row && (col + d) < Col; d++){
        if(board[row + d][col + d] != nowPlayer) break;
        lenDiaR++;
    }
    for(int d = 1; (row - d) >= 0 && (col - d) >= 0; d++){
        if(board[row - d][col - d] != nowPlayer) break;
        lenDiaR++;
    }

    //左斜め判定
    int lenDiaL = 1;
    for(int d = 1; (row + d) < Row && (col - d) >= 0; d++){
        if(board[row + d][col - d] != nowPlayer) break;
        lenDiaL++;
    }
    for(int d = 1; (row - d) >= 0 && (col + d) < Col; d++){
        if(board[row - d][col + d] != nowPlayer) break;
        lenDiaL++;
    }

    if(lenRow >= 4 || lenCol >= 4 || lenDiaR >= 4 || lenDiaL >= 4) {
        if(nowPlayer == boardState::PLAYER1) nowGameState = gameState::P1WIN;
        else nowGameState = gameState::P2WIN;
        return true;
    }
    else return false;

}

boardState Board::getPiece(int row, int col)const{
    return board[row][col];
}

gameState Board::getNowState()const{
    return nowGameState;
}

boardState Board::getNowPlayer()const{
    return nowPlayer;
}

int Board::getColStack(int col)const {
    return colStack[col];
}