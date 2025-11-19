#include "game.h"
#include <random>
#include <ctime>
#include "color.h"

using namespace std;

Game::Game()
{
	srand(time(NULL)); //moi van random khac nhau
	grid = Grid();
	blocks = GetAllBlocks();
	currentBlock = GetRandomBlock();
	nextBlock = GetRandomBlock();
	gameOver = false;
	score = 0;
	InitAudioDevice();
	music = LoadMusicStream("music.mp3"); //nhac nen
	PlayMusicStream(music);
	rotateSound = LoadSound("rotate.mp3"); //nhac luc xoay khoi
	clearSound = LoadSound("clear.mp3"); //nhac ket thuc game
	high_score = 0;
}
Game::~Game() {
	UnloadSound(rotateSound);
	UnloadSound(clearSound);
	UnloadMusicStream(music); //huy bo nhac truoc khi dong
	CloseAudioDevice();
}

Block Game::GetRandomBlock()
{
	//kiem tra vector khoi co rong khong
	if (blocks.empty())
	{
		blocks = GetAllBlocks();
	}
	int randomIndex = rand() % blocks.size();
	Block block = blocks[randomIndex];

	//xoa khoi vector de lan sau ko goi no nua
	blocks.erase(blocks.begin() + randomIndex);
	return block;
}

vector<Block> Game::GetAllBlocks()
{
	vector<Block> all = { IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };
	// Tron ngau nhien thu tu cac block moi lan goi
	random_shuffle(all.begin(), all.end());
	return all;
}

//tao 2 thuoc tinh cho khoi hien tai va khoi tiep theo
void Game::Draw()
{
	grid.Draw();
	currentBlock.Draw(11, 11);
	switch (nextBlock.id)
	{
	case 3:
		nextBlock.Draw(510, 580);
		break;
	case 4:
		nextBlock.Draw(510, 560);
		break;
	default:
		nextBlock.Draw(540, 540);
		break;
	}
}

void Game::HandleInput()
{
	int keyPressed = GetKeyPressed();
	//kiem tra player nhan phim nao + active
	if (gameOver && keyPressed != 0)
	{
		gameOver = false;
		Reset();
		PlayMusicStream(music);
	}
	switch (keyPressed)
	{
		// keyPressed = KEY_LEFT ?
	case KEY_LEFT:
		MoveBlockLeft();
		break;
	case KEY_RIGHT:
		MoveBlockRight();
		break;
	case KEY_DOWN:
		MoveBlockDown();
		break;
	case KEY_UP:
		RotateBlock();
		break;
	default:
		break;
	}
}

void Game::MoveBlockLeft()
{
	if (!gameOver)
	{
		currentBlock.Move(0, -1);
		if (IsBlockOutside() || BlockFits() == false)
		{
			currentBlock.Move(0, 1);
		}
	}
}

void Game::MoveBlockRight()
{
	if (!gameOver)
	{
		currentBlock.Move(0, 1);
		if (IsBlockOutside() || BlockFits() == false)
		{
			currentBlock.Move(0, -1);
		}
	}
}

void Game::MoveBlockDown()
{
	if (!gameOver)
	{
		currentBlock.Move(1, 0);
		if (IsBlockOutside() || BlockFits() == false)
		{
			currentBlock.Move(-1, 0);
			LockBlock();
		}
		else
		{
			UpdateScore(0, 1); // +1 điem moi lan khoi roi xuong
		}
	}
}

bool Game::IsBlockOutside()
{
	vector<Position> tiles = currentBlock.GetCellPositions();

	//kiem tra bat ky o nao cua khoi nam ngoai grid
	for (Position item : tiles)
	{
		if (grid.IsCellOutside(item.row, item.column))
		{
			return true;
		}
	}
	return false;
}
void Game::RotateBlock()
{
	if (!gameOver)
	{
		currentBlock.Rotate();
		if (IsBlockOutside() || BlockFits() == false)
		{
			currentBlock.UndoRotation();
		}
		else
		{
			PlaySound(rotateSound);
		}
	}
}
void Game::LockBlock()
{
	vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles)
	{
		grid.grid[item.row][item.column] = currentBlock.id;
		//luu id cua block trong grid
	}
	currentBlock = nextBlock;
	nextBlock = GetRandomBlock();

	// Kiem tra xem khoi moi co cho đe xuat hien khong
	if (!BlockFits())  // Neu khong con cho -> game over
	{
		gameOver = true;
		StopMusicStream(music);
		PlaySound(clearSound); 
		return;
	}
	int rowsCleared = grid.ClearFullRows();
	if (rowsCleared > 0)
	{
		PlaySound(clearSound);
		UpdateScore(rowsCleared, 0);
	}
	
}
bool Game::BlockFits()
{
	vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles)
	{
		//kiem tra xem co o nao bi chiem khong
		if (grid.IsCellEmpty(item.row, item.column) == false)
		{
			return false;
		}
	}
	return true;
}
void Game::Reset()
{
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
}

void Game::UpdateScore(int linesCleared, int moveDownPoints)
{
	score += moveDownPoints * 10;
    switch (linesCleared)
    {
    case 1:
        score += 100;
        break;
    case 2:
        score += 300;
        break;
    case 3:
        score += 500;
        break;
    default:
        break;

    }
}