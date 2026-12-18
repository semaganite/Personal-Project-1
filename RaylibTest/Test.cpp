#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h> 

#define PLAYER_MAX_LIFE         5
#define LINES_OF_BRICKS         5
#define BRICKS_PER_LINE        20
typedef struct player {
	Vector2 position;
	Vector2 size;
	int lives;
}player;
//__________________________________________________________
typedef struct ball {
	Vector2 position;
	Vector2 speed;
	float radius;
	bool active;
	Color BallColour;
}ball;
//__________________________________________________________
typedef struct brick {
	Vector2 position;
	bool active;
}brick;

// Declaring Universal Variables
static const int WindowWidth = 800;
static const int WindowLength = 450;
static bool gameover = false;
static bool PauseState = false;

static brick BrickObject[LINES_OF_BRICKS][BRICKS_PER_LINE] = { 0 };
static player PlayerObject = { 0 };
static ball BallObject = { 0 };
static Vector2 brickSize = { 0 };
//declaring functions

 void InitGame(void);
 void UpdateGame(void);
 void UnloadGame(void);
 void UpdateFrameGame(void); //Updates the game frame in the main game loop
 void DrawGame(void);
int main() {

	SetTargetFPS(60);
	//Initializing objects for the game
		InitWindow(WindowWidth, WindowLength, "raylib - blank screen");
		InitGame();
		while (!WindowShouldClose()) {
		
		
		}
		CloseWindow();
		return 0;
}
void InitGame(void) {
	brickSize = { WindowWidth / 2 , WindowLength * 7 / 8 };
	BallObject.position = { PlayerObject.position.x, PlayerObject.position.y - PlayerObject.size.y / 2 - BallObject.radius };
	BallObject.speed = { 0, 0 };
	BallObject.radius = 7;
	BallObject.active = false;
	int initialDownPos = 20;
	for (int i = 0; i < LINES_OF_BRICKS; i++)
	{
		for (int j = 0; j < BRICKS_PER_LINE; j++)
		{
			BrickObject[i][j].position ={ j * brickSize.x + brickSize.x / 2, i * brickSize.y + initialDownPos};
			BrickObject[i][j].active = true;
		}
	}

}
void UpdateGame(void) {
	if (!gameover) {
		if (IsKeyPressed(KEY_P)) {
			PauseState = !PauseState;
		}
		if (!PauseState) {
//MOVEMENT LOGIC GOES HERE
			if (IsKeyReleased(KEY_A)) PlayerObject.position.x -= 5;
			if (IsKeyPressed(KEY_D)) PlayerObject.position.x +=5;
		}
}

}
void UpdateFrameGame(void)
{
	UpdateGame();
	DrawGame();
}