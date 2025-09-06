//============================================================================
// Name        : Abdullah Ilyas
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Tetris...
//============================================================================
#ifndef TETRIS_CPP_
#define TETRIS_CPP_
#include "util.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sstream>
#include <cmath>
#include <fstream>
using namespace std;

const int width = 650;
const int height = 650;
double directionX = 21;
double directionY = 0;
double startx = 300, starty = 300;
const int squareSize = 24;
const int maxSegments = 100;
int snakeX[maxSegments];
int snakeY[maxSegments];
int currentSegments = 3; // Initial length of the snake

int hurdleX[3] = {160, 400, 490};
int hurdleY[3] = {160, 160, 260};

int fruitX[5];
int fruitY[5];

int score = -20;
int fps = 700.0;

int fruitChangeTimer = 25 * FPS;

int powerFoodX, powerFoodY;
int powerFoodTimer = 30 * FPS;    // Time for power food to appear
int powerFoodDuration = 15 * FPS; // time for power food to disappear after 15 seconds
bool powerFoodActive = false;

bool gameover = false;

int highestScore = 0;

void SetCanvasSize(int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void initializeSnake()
{
    snakeX[0] = 0;
    snakeY[0] = 0;
}

void snake()
{
    for (int i = 0; i < maxSegments; i++)
    {
        if (i == 0)
        {

            DrawCircle(snakeX[i] + 10, snakeY[i] + 10, 12, colors[BLUE]);
        }
        else if (i % 2 == 0)
        {

            DrawSquare(snakeX[i], snakeY[i], 24, colors[GREEN]);
        }
        else if (i % 2 == 1)
        {
            DrawSquare(snakeX[i], snakeY[i], 24, colors[FLORAL_WHITE]);
        }
    }
}
// for snake
void moveSnake()
{
    // Move each segment
    for (int i = currentSegments - 1; i > 0; i--)
    {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    // Move the head based on the direction
    snakeX[0] += directionX;
    snakeY[0] += directionY;
}

void handleWallCollision()
{
    // Wrap around when reaching window edges
    if (snakeX[0] >= width)
    {
        snakeX[0] = 0;
    }
    else if (snakeX[0] < 0)
    {
        snakeX[0] = width - squareSize;
    }

    if (snakeY[0] >= height)
    {
        snakeY[0] = 0;
    }
    else if (snakeY[0] < 0)
    {
        snakeY[0] = height - squareSize;
    }
}

// for hurdle
bool isFruitOverlappingHurdle(int x, int y)
{

    for (int i = 0; i < 3; i++)
    {
        if ((x < hurdleX[i] + squareSize && x + squareSize > hurdleX[i] &&
             y < hurdleY[i] + squareSize && y + squareSize > hurdleY[i]))
        {
            return true;
        }
    }
    return false;
}
// for fruits


void initializeFruits()
{
    // Initialize fruits' positions
    for (int i = 0; i < 5; ++i)
    {
        do
        {
            fruitX[i] = rand() % 623;
            fruitY[i] = rand() % 623;
        } while (isFruitOverlappingHurdle(fruitX[i], fruitY[i]));
    }
}
void drawFruits()
{
    for (int i = 0; i < 5; i++)
    {
        bool sameRow = false;
        bool sameCol = false;

        for (int j = 0; j < i; ++j)
        {
            if (fruitX[i] == fruitX[j])
                sameCol = true;

            if (fruitY[i] == fruitY[j])
                sameRow = true;
        }

        if (sameRow || sameCol)
            continue;

        DrawCircle(fruitX[i] + squareSize / 2, fruitY[i] + squareSize / 2, 10, colors[RED]);
    }
}
void updateFruits()
{

    fruitChangeTimer--;

    if (fruitChangeTimer <= 0)
    {

        for (int i = 0; i < 5; ++i)
        {
            do
            {
                fruitX[i] = rand() % (width - squareSize);
                fruitY[i] = rand() % (height - squareSize);
            } while (isFruitOverlappingHurdle(fruitX[i], fruitY[i]));
        }

        fruitChangeTimer = 25 * FPS;
    }
}

void handleFruitCollision()
{
    // Check for collision with fruits
    for (int i = 0; i < 5; ++i)
    {
        if (snakeX[0] < fruitX[i] + squareSize &&
            snakeX[0] + squareSize > fruitX[i] &&
            snakeY[0] < fruitY[i] + squareSize &&
            snakeY[0] + squareSize > fruitY[i])
        {
            // Snake ate the fruit  increase the length
            if (currentSegments < maxSegments)
            {
                currentSegments++;
                // Respawn the eaten fruit at a new position
                fruitX[i] = rand() % (width / squareSize) * squareSize;
                fruitY[i] = rand() % (height / squareSize) * squareSize;

                score += 1;
                fps -= 10;
            }
        }
    }
}

void updatepowerfood()
{
    if (!powerFoodActive) // not active
    {
        powerFoodTimer--;
        if (powerFoodTimer <= 0)
        {
            powerFoodActive = true; // make it active;
            powerFoodX = rand() % 623;
            powerFoodY = rand() % 623;
            powerFoodTimer = 30 * FPS;
        }
    }
    else
    {
        // if it is active;
        powerFoodDuration--;
        if (powerFoodDuration <= 0)
        {
            powerFoodActive = false;
            powerFoodDuration = 15 * FPS;
        }
    }
}

void drawpowerfood()
{
    if (powerFoodActive == true)
    {
        DrawCircle(powerFoodX + squareSize / 2, powerFoodY + squareSize / 2, 20, colors[ORANGE]);
    }
}

void handpowerfoodcollision()
{
    if (snakeX[0] < powerFoodX + squareSize &&
        snakeX[0] + squareSize > powerFoodX &&
        snakeY[0] < powerFoodY + squareSize &&
        snakeY[0] + squareSize > powerFoodY)
    {

        score += 20;
        powerFoodActive = false;
        powerFoodDuration = 15 * FPS;

        // Update the position of the power food
        powerFoodX = rand() % (width - squareSize);
        powerFoodY = rand() % (height - squareSize);
    }
}

void collidewithhurdle()
{

    // Check for collision with the hurdle
    if ((160 <= snakeX[0] && snakeX[0] <= 260 && 160 <= snakeY[0] && snakeY[0] <= 170) ||
        (400 <= snakeX[0] && snakeX[0] <= 490 && 160 <= snakeY[0] && snakeY[0] <= 170) ||
        (490 <= snakeX[0] && snakeX[0] <= 505 && 160 <= snakeY[0] && snakeY[0] <= 270))
    {
        gameover = true;
    }
}

void checkSelfCollision()
{
    // Check for self-collision
    for (int i = 1; i < currentSegments; ++i)
    {
        if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])

        {

            gameover = true;
        }
    }
}
// file handling
void saveHighestScore()
{
    ofstream file("highest_score.txt");
    if (file.is_open())
    {
        file << highestScore;
        file.close();
    }
}

void inputHighestScore()
{
    ifstream file("highest_score.txt");
    if (file.is_open())
    {
        file >> highestScore;
        file.close();
    }
}

void updateSnake()
{
    if (!gameover)
    {
        moveSnake();
        handleWallCollision();
        handleFruitCollision();
        checkSelfCollision();
        collidewithhurdle();
        updateFruits();
        updatepowerfood();
        handleFruitCollision();
        handpowerfoodcollision();
        if (score > highestScore)
        {
            highestScore = score;
            saveHighestScore();
        }
    }
}

void NonPrintableKeys(int key, int x, int y)
{

    if (key == GLUT_KEY_LEFT && directionX != squareSize)
    {
        directionX = -squareSize;
        directionY = 0;
    }
    else if (key == GLUT_KEY_RIGHT && directionX != -squareSize)
    {
        directionX = squareSize;
        directionY = 0;
    }
    else if (key == GLUT_KEY_UP && directionY != -squareSize)
    {
        directionX = 0;
        directionY = squareSize;
    }
    else if (key == GLUT_KEY_DOWN && directionY != squareSize)
    {
        directionX = 0;
        directionY = -squareSize;
    }

    glutPostRedisplay();
}

void restartGame()
{
    currentSegments = 3;
    initializeSnake();
    initializeFruits();

    // Clear previous snake positions
    for (int i = 1; i < maxSegments; ++i)
    {
        snakeX[i] = 0;
        snakeY[i] = 0;
    }

    score = 0;
    fps = 700.0;
    gameover = false;
    updateSnake();
}

void Timer(int m)
{

    // implement your functionality here
    snake();
    glutPostRedisplay();
    updateSnake();
    // once again we tell the library to call our Timer function after next 1000/FPS
    if (!gameover)
    {
        glutTimerFunc(fps / FPS, Timer, 0);
    }
}

void drawGameOver()
{
    DrawString(width / 2 - 70, height / 2, "Game Over", colors[LIGHT_GOLDEN_ROD_YELLOW]);
    DrawString(width / 2 - 70, height / 2 - 70, "Your SCORE is: " + to_string(score), colors[LIGHT_GOLDEN_ROD_YELLOW]);
    DrawString(width / 2 - 70, height / 2 - 140, "Highest Score: " + to_string(highestScore), colors[LIGHT_GOLDEN_ROD_YELLOW]);
    if (score > highestScore)
    {
        highestScore = score;
        saveHighestScore();
    }
}
void PrintableKeys(unsigned char key, int x, int y)
{
    if (key == KEY_ESC)
    {
        exit(1);
    }
    if (key == 'R' || key == 'r')
    {
        if (gameover)
        {
            restartGame();
            glutTimerFunc(85.0 / FPS, Timer, 0);
            glutPostRedisplay();
        }
    }

    else if (int(key) == 13)
    {
    }

    glutPostRedisplay();
}

void Display()
{

    if (gameover == false)
    {
        glClearColor(0.0, 0.0, 0.0, 0.0);
        glClear(GL_COLOR_BUFFER_BIT);

        snake();

        drawFruits();

        drawpowerfood();
        DrawString(0, 623, "SCORE: " + to_string(score), colors[MISTY_ROSE]);

        DrawLine(0, 650, 0, 0, 5, colors[MISTY_ROSE]);
        DrawLine(0, 650, 650, 650, 5, colors[MISTY_ROSE]);
        DrawLine(650, 650, 650, 0, 5, colors[MISTY_ROSE]);
        DrawLine(0, 0, 650, 0, 5, colors[MISTY_ROSE]);

        DrawLine(160, 160, 260, 160, 24, colors[LIGHT_SEA_GREEN]);
        DrawLine(400, 160, 490, 160, 24, colors[LIGHT_SEA_GREEN]);
        DrawLine(490, 160, 490, 260, 24, colors[LIGHT_SEA_GREEN]);
    }
    else
    {
        glClearColor(0.0, 0.0, 0.0, 0.0);
        glClear(GL_COLOR_BUFFER_BIT);
        drawGameOver();
    }

    glutSwapBuffers(); // do not modify this line..
}

int main(int argc, char *argv[])
{

    int width = 650, height = 650;
    InitRandomizer();
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(width, height);
    glutCreateWindow("PF's Snake Game");
    SetCanvasSize(width, height);
    initializeSnake();
    initializeFruits();
    glutDisplayFunc(Display);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutTimerFunc(85.0 / FPS, Timer, 0);
    glutMainLoop();
    inputHighestScore();
    restartGame();
    return 1;
}
#endif
