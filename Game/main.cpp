//#include <bits/stdc++.h>
#define _CRT_SECURE_NO_WARNINGS
#include <raylib.h>
#include "game.h"
#include "color.h"
#include <iostream>
#include "stdio.h"
#include <string>
#include <fstream>

using namespace std;
//Trang thai game
enum gameState {
    menu,
    instruct,
    gameplay,
    Level,
    Audio
};

gameState GameState = menu;

double fallTimer = 0.0;
double fallSpeed = 0.6;
double noise = 0.2f;
bool startGame = false;
bool Pause = false;
double lastUpdateTime = 0;

//kiem tra thoi gian troi qua ke tu lan last upd cua game
bool EventTriggered(double interval)
{
    double currentTime = GetTime(); //lay thoi gian hien tai
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

// ham luu highscore vao file
void SaveHighScore(int highscore)
{
    std::ofstream file("highscore.dat", std::ios::binary);
    if (file.is_open())
    {
        file.write(reinterpret_cast<const char*>(&highscore), sizeof(highscore));
        file.close();
    }
}

// ham doc highscore tu file
int LoadHighScore()
{
    int highscore = 0;
    std::ifstream file("highscore.dat", std::ios::binary);
    if (file.is_open())
    {
        file.read(reinterpret_cast<char*>(&highscore), sizeof(highscore));
        file.close();
    }
    return highscore;
}

int main()
{
    Color DarkBlue = { 44, 44, 127, 255 };
    Color LightRed = { 255, 102, 102, 255 };
    InitWindow(1000, 1200, "TETRIS");
    SetTargetFPS(60);
    Font font = LoadFontEx("monogram.ttf", 64, 0, 0); //nap font chu tuy chinh tu tep .ttf 
    Game game = Game();

    //doc highscore khi khoi dong game
    game.high_score = LoadHighScore();

    //tao background menu
    Image back = LoadImage("backgr1.png");
    Texture2D backtext = LoadTextureFromImage(back);
    UnloadImage(back);
    Image back2 = LoadImage("backgr2.png");
    Texture2D backtext2 = LoadTextureFromImage(back2);
    UnloadImage(back2);
    Image back3 = LoadImage("backgr3.png");
    Texture2D backtext3 = LoadTextureFromImage(back3);
    UnloadImage(back3);

    while (WindowShouldClose() == false)
    {
        //pause khi dang trong gameplay
        if (GameState == gameplay && IsKeyPressed(KEY_SPACE)) {
            Pause = !Pause;
        }

        //reset, quay ve menu khi khong pause
        else if (IsKeyPressed(KEY_ENTER)) {
            GameState = menu;
            game.Reset();
            Pause = false; // Reset trang thai pause
        }

        UpdateMusicStream(game.music);
        game.HandleInput();

        //kiem tra va cap nhat highscore
        if (game.score > game.high_score)
        {
            game.high_score = game.score;
            SaveHighScore(game.high_score); // luu ngay khi co highscore moi
        }

        // xu ly input va game logic khi khong pause
        if (!Pause && GameState == gameplay)
        {
            double currentSpeed = fallSpeed;

            // Tang toc do khi nhan ↓
            if (IsKeyDown(KEY_DOWN)) {
                currentSpeed = fallSpeed / 4.0;
            }

            // Khi du thoi gian thi block roi 1 hang
            if (fallTimer >= currentSpeed) {
                game.MoveBlockDown();
                fallTimer = 0.0;
            }
        }
        double delta = GetFrameTime(); // thoi gian giua 2 frame (giay)
        fallTimer += delta;
        BeginDrawing();
        ClearBackground(DarkBlue);

        //menu
        if (GameState == menu) {
            DrawTexture(backtext, 0, 0, WHITE);
            DrawText("TETRIS", 670 / 2 - MeasureText("TETRIS", 40) / 2, 40, 120, WHITE);

            //hien thi highscore tren menu
            string highscoreText = "Highscore: " + to_string(game.high_score);
            DrawText(highscoreText.c_str(), 270, 220, 60, YELLOW);

            Rectangle startButton = { 350, 350, 300, 100 };
            DrawRectangleRounded(startButton, 0.5, 30, GRAY);
            DrawText("Start Game", startButton.x + 40, startButton.y + 25, 40, WHITE);

            Rectangle instruction = { 350, 500, 300, 100 };
            DrawRectangleRounded(instruction, 0.5, 30, Cyan);
            DrawText("Instruction", instruction.x + 40, instruction.y + 25, 40, WHITE);

            Rectangle Score = { 350, 650, 300, 100 };
            DrawRectangleRounded(Score, 0.5, 30, Orange);
            DrawText("Game Mode", Score.x + 40, Score.y + 25, 40, WHITE);

            //click chuot trong menu chinh
            if (CheckCollisionPointRec(GetMousePosition(), startButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                GameState = gameplay;
                Pause = false;
            }
            if (CheckCollisionPointRec(GetMousePosition(), instruction) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                GameState = instruct;
                Pause = false;
            }
            if (CheckCollisionPointRec(GetMousePosition(), Score) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                GameState = Level;
                Pause = false;
            }

        }

        //gamePlay
        else if (GameState == gameplay) {

            DrawFPS(900, 70);
            DrawTextEx(font, "Score", { 745, 53 }, 45, 2, WHITE);
            DrawTextEx(font, "Next", { 764, 450 }, 45, 2, WHITE);
            DrawTextEx(font, "Highscore: ", { 700, 250 }, 45, 2, WHITE);

            if (game.gameOver)
            {
                // luu highscore khi game over
                if (game.score > LoadHighScore())
                {
                    SaveHighScore(game.score);
                }

                PlaySound(game.clearSound);
                SetSoundVolume(game.clearSound, 0.5f);
                DrawTextEx(font, "GAME OVER", { 700, 850 }, 40, 2, WHITE);

                // hien thi highscore moi neu co
                if (game.score == game.high_score)
                {
                    DrawTextEx(font, "NEW HIGHSCORE!", { 650, 800 }, 30, 2, YELLOW);
                }
                Rectangle restart = { 677, 900, 230, 100 };
                DrawRectangleRec(restart, GRAY);
                DrawText("Return", restart.x + 40, restart.y + 15, 40, DARKBLUE);
                //game over --> return to menu
                if (CheckCollisionPointRec(GetMousePosition(), restart) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    GameState = menu;
                }
            }
            DrawRectangleRounded({ 636, 110, 336, 120 }, 0.3f, 6, LightBlue);
            DrawRectangleRounded({ 636, 300, 336, 120 }, 0.3f, 6, LightBlue);

            char scoreText[10];
            sprintf_s(scoreText, "%d", game.score);
            Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);
            DrawTextEx(font, scoreText, { 636 + (340 - textSize.x) / 2, 140 }, 45, 2, WHITE);
            // o next
            DrawRectangleRounded({ 636, 500, 336, 200 }, 0.3f, 6, LightBlue);
            string high = to_string(game.high_score);
            DrawTextEx(font, high.c_str(), { 760, 336 }, 40, 3, WHITE);
            game.Draw();

            // hien thi thong bao pause
            if (Pause) {
                //overlay mo
                DrawRectangle(0, 0, 1000, 1200, { 0, 0, 0, 128 });
                const char* pauseText = "PAUSE";
                int fontSize = 120;
                int textWidth = MeasureText(pauseText, fontSize);
                int textX = (1000 - textWidth) / 2;
                int textY = (1200 - fontSize) / 2;

                DrawText(pauseText, textX, textY, fontSize, WHITE);
            }
            //pause, khong pause    
            static double fallTimer = 0.0;
            double delta = GetFrameTime();

            if (!Pause && !game.gameOver)
            {
                fallTimer += delta;

                double currentSpeed = fallSpeed;
                if (IsKeyDown(KEY_DOWN)) {
                    currentSpeed = fallSpeed / 4;
                }

                if (fallTimer >= currentSpeed) {
                    game.MoveBlockDown();
                    fallTimer = 0.0;
                }

                game.HandleInput();
            }
        }

        //instruct
        else if (GameState == instruct) {
            DrawTexture(backtext3, 0, 0, WHITE);
            DrawText("Instructions", 800 / 2 - MeasureText("Instructions", 40) / 2, 20, 80, WHITE);
            DrawText("Enter : return to the Main Menu ", 50, 200, 40, WHITE);
            DrawText("Arrow up key : rotate blocks ", 50, 300, 40, WHITE);
            DrawText("Arrow left key : move blocks left ", 50, 400, 40, WHITE);
            DrawText("Arrow right key : move blocks right ", 50, 500, 40, WHITE);
            DrawText("Arrow down key : move the blocks down ", 50, 600, 40, WHITE);
            DrawText("When game over, press arrow key to continue ", 50, 700, 39, WHITE);
            DrawText("Space bar : stop and continue the game  ", 50, 800, 40, WHITE);
        }

        //level
        else if (GameState == Level)
        {
            DrawTexture(backtext2, 0, 0, WHITE);
            //ve o va chu easy
            Rectangle easy = { 350, 200, 300, 100 };
            DrawRectangleRounded(easy, 0.5f, 30, LightRed);
            DrawText("easy", easy.x + 100, easy.y + 15, 40, DARKBLUE);
            if (CheckCollisionPointRec(GetMousePosition(), easy) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                //easy
                fallSpeed = 1; // Easy: chậm
                GameState = menu;
                Pause = false;
            }
            Rectangle medium = { 350, 400, 300, 100 };
            //ve o va chu medium
            DrawRectangleRounded(medium, 0.5f, 30, LightRed);
            DrawText("medium", medium.x + 80, medium.y + 15, 40, DARKBLUE);
            if (CheckCollisionPointRec(GetMousePosition(), medium) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                //medium
                fallSpeed = 0.6; // Medium: bình thường
                GameState = menu;
                Pause = false;
            }
            Rectangle hard = { 350, 600, 300, 100 };

            DrawRectangleRounded(hard, 0.5f, 30, LightRed);
            DrawText("hard", hard.x + 100, hard.y + 15, 40, DARKBLUE);
            if (CheckCollisionPointRec(GetMousePosition(), hard) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                //hard
                fallSpeed = 0.3  ; // Hard: nhanh
                GameState = menu;
                Pause = false;
            }
        }
        EndDrawing();
    }
    CloseWindow();
    UnloadTexture(backtext);
    UnloadTexture(backtext2);
    UnloadTexture(backtext3);
    return 0;
}