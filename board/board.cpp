#include"board.h"
#include<iostream>
#include<string>
using namespace std;
bool board::isPathClear(int startRow, int startCol, int endRow, int endCol)
{
    int rowDirection = 0;
    int colDirection = 0;

    if (endRow > startRow)
    {
        rowDirection = 1;
    }
    else if (endRow < startRow)
    {
        rowDirection = -1;
    }

    if (endCol > startCol)
    {
        colDirection = 1;
    }
    else if (endCol < startCol)
    {
        colDirection = -1;
    }

    int currentRow = startRow + rowDirection;
    int currentCol = startCol + colDirection;

    while (currentRow != endRow || currentCol != endCol)
    {
        if (chessboard[currentRow][currentCol] != NULL)
        {
            return false;
        }

        currentRow += rowDirection;
        currentCol += colDirection;
    }

    return true;
}


bool board::wouldCauseCheck(int oldRow,
    int oldCol,
    int newRow,
    int newCol)
{
    piece* movingPiece = chessboard[oldRow][oldCol];

    piece* capturedPiece = chessboard[newRow][newCol];

    chessboard[newRow][newCol] = movingPiece;

    chessboard[oldRow][oldCol] = NULL;

    int originalRow = movingPiece->getrow();
    int originalCol = movingPiece->getcol();

    movingPiece->setposition(newRow, newCol);

    bool check = ischeck(movingPiece->getcolor());

    chessboard[oldRow][oldCol] = movingPiece;

    chessboard[newRow][newCol] = capturedPiece;

    movingPiece->setposition(originalRow, originalCol);

    return check;
}


piece* board::getPiece(int i, int j)
{
    return chessboard[i][j];
}