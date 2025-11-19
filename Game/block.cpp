#include "block.h"

// constructor
Block::Block()
{
    cellSize = 60;
    rotationState = 0;
    colors = GetCellColors(); //vector chua tat ca cac mau
    rowOffset = 0;
    columnOffset = 0;
}
// ve khoi
void Block::Draw(int offsetX, int offsetY)
{
    // truy suat vector cac vi tri cho trang thai xoay hien tai
    vector<Position> tiles = GetCellPositions();
    for (Position item : tiles)
    {
        DrawRectangle(item.column * cellSize + offsetX, item.row * cellSize + offsetY, cellSize - 1, cellSize - 1, colors[id]);
    }
}

// Di chuyen khoi
void Block::Move(int rows, int columns)
{
    rowOffset += rows;
    columnOffset += columns;
}

// tra ve vi tri cac cell bi chiem voi do lech ap dung tron vector
vector<Position> Block::GetCellPositions()
{
    // vi tri mac dinh
    vector<Position> tiles = cells[rotationState];

    // vector chua cac o da di chuyen
    vector<Position> movedTiles;

    for (Position item : tiles)
    {
        Position newPos = Position(item.row + rowOffset, item.column + columnOffset);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}

// xoay khoi
void Block::Rotate()
{
    rotationState++;

    //kiem tra trang thai xoay co bang so trang thai xoay khoi co khong
    if (rotationState == (int)cells.size())
    {
        rotationState = 0;
    }
}

void Block::UndoRotation()
{
    rotationState--;
    if (rotationState == -1)
    {
        rotationState = (int)cells.size() - 1;
    }
}