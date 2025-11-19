#pragma once
#include "grid.h"
#include "blocks.cpp"

using namespace std;
class Game
{
public:
	Game();
	~Game();
	Block GetRandomBlock();
	Grid grid;
	vector<Block> GetAllBlocks();
	void Draw();
	void HandleInput();  //add keyboard to game
	void MoveBlockLeft();
	void MoveBlockRight();
	void MoveBlockDown();
	bool gameOver;
	int score;
	int high_score;
	Music music;
	Sound clearSound;         
	Sound rotateSound;
	void Reset();

private:
	bool IsBlockOutside(); //kiem tra block co ra khoi grid
	void RotateBlock();
	void LockBlock();
	bool BlockFits(); //kiem tra moi cell cua 1 block co tren 1 o trong cua grid 
	void UpdateScore(int linesCleared, int moveDownPoints);
	vector<Block> blocks;
	Block currentBlock;
	Block nextBlock;
};
