#pragma once
//#include <bits/stdc++.h>
#include <vector>
#include <map>
#include "position.h"
#include "color.h"
#include <raylib.h>

using namespace std;

class Block
{
public:
    Block();
    //mot khoi co mot id rieng biet 
    int id;
    void Draw(int offsetX, int offsetY);
    map<int, vector<Position>> cells;
    void Move(int rows, int columns);
    vector<Position> GetCellPositions();
    void Rotate();
    void UndoRotation();

private:
    int cellSize;
    //trang thai xoay cua khoi
    int rotationState;
    //thuoc tinh color
    vector<Color> colors;
    //cap nhat vi tri moi o
    int rowOffset;
    int columnOffset;
}; 
