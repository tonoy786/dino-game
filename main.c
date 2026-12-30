#include "raylib.h"
#include <stdio.h>

#define WIDTH 900
#define HEIGHT 450
#define GROUND 350

#define JUMP_POWER -780
#define GRAVITY_UP 2200
#define GRAVITY_SHORT 3500
#define GRAVITY_DOWN 2800

#define START_SPEED 450
#define MAX_SPEED 850

#define CACTUS_GAP 45
#define CLOUDS 4

#define MENU 0
#define PLAYING 1
#define GAME_OVER 2
#define ABOUT 3

int state = MENU;
int score = 0;
int highScore = 0;
float scoreTimer = 0;
float speed = START_SPEED;

Rectangle dino = {80, 290, 45, 60};
float velocityY = 0;
bool jumping = false;
float legTimer = 0;
int legFrame = 0;

Rectangle cactus = {1000, 295, 25, 55};
int cactusCount = 1;

Rectangle bird = {1200, 250, 50, 25};
bool birdActive = false;
float birdTimer = 0;
float wingTimer = 0;
int wingFrame = 0;

float cloudX[CLOUDS] = {80, 330, 600, 860};
float cloudY[CLOUDS] = {70, 40, 95, 55};

Rectangle startButton = {350, 180, 200, 50};
Rectangle aboutButton = {350, 245, 200, 50};
Rectangle backButton = {350, 385, 200, 45};
Rectangle restartButton = {350, 240, 200, 50};
Rectangle menuButton = {350, 305, 200, 50};

void LoadHighScore()
{
    FILE *file = fopen("highscore.txt", "r");

    if (file != NULL)
    {
        fscanf(file, "%d", &highScore);
        fclose(file);
    }
}

void SaveHighScore()
{
    FILE *file = fopen("highscore.txt", "w");

    if (file != NULL)
    {
        fprintf(file, "%d", highScore);
        fclose(file);
    }
}

void ResetGame()
{
    score = 0;
    scoreTimer = 0;
    speed = START_SPEED;

    dino.y = GROUND - dino.height;
    velocityY = 0;
    jumping = false;

    cactus.x = 1000;
    cactusCount = 1;

    birdActive = false;
    birdTimer = 0;

    state = PLAYING;
}

bool ButtonClicked(Rectangle button)
{
    Vector2 mouse = GetMousePosition();

    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, button);
}

void UpdateDino(float dt)
{
    float gravity = GRAVITY_DOWN;

    if (IsKeyPressed(KEY_SPACE) && !jumping)
    {
        velocityY = JUMP_POWER;
        jumping = true;
    }

    if (velocityY < 0 && IsKeyDown(KEY_SPACE))
    {
        gravity = GRAVITY_UP;
    }
    else if (velocityY < 0)
    {
        gravity = GRAVITY_SHORT;
    }

    dino.y += velocityY * dt;
    velocityY += gravity * dt;

    if (dino.y + dino.height >= GROUND)
    {
        dino.y = GROUND - dino.height;
        velocityY = 0;
        jumping = false;
    }

    legTimer += dt;

    if (legTimer >= 0.1)
    {
        legFrame = 1 - legFrame;
        legTimer = 0;
    }
}

void UpdateCactus(float dt)
{
    cactus.x -= speed * dt;

    float lastX = cactus.x + (cactusCount - 1) * CACTUS_GAP;

    if (lastX + cactus.width + 10 < 0)
    {
        cactus.x = WIDTH + GetRandomValue(250, 450);
        cactusCount = GetRandomValue(1, 3);
    }
}

void UpdateBird(float dt)
{
    birdTimer += dt;

    if (score >= 100 && !birdActive && birdTimer >= 3 && cactus.x > 150 && cactus.x < 300)
    {
        bird.x = WIDTH + 100;
        bird.y = GetRandomValue(230, 275);
        birdActive = true;
        birdTimer = 0;
    }

    if (birdActive)
    {
        bird.x -= (speed + 50) * dt;

        if (bird.x + bird.width < 0)
        {
            birdActive = false;
        }
    }

    wingTimer += dt;

    if (wingTimer >= 0.2)
    {
        wingFrame = 1 - wingFrame;
        wingTimer = 0;
    }
}

void UpdateClouds(float dt)
{
    float cloudSpeed = 15;

    if (state == PLAYING)
    {
        cloudSpeed = speed * 0.1;
    }

    for (int i = 0; i < CLOUDS; i++)
    {
        cloudX[i] -= cloudSpeed * dt;

        if (cloudX[i] < -100)
        {
            cloudX[i] = WIDTH + GetRandomValue(20, 150);
            cloudY[i] = GetRandomValue(35, 120);
        }
    }
}

void UpdateScore(float dt)
{
    scoreTimer += dt;

    if (scoreTimer >= 0.1)
    {
        score++;
        scoreTimer = 0;
    }

    if (score > highScore)
    {
        highScore = score;
    }

    speed = START_SPEED + score * 2;

    if (speed > MAX_SPEED)
    {
        speed = MAX_SPEED;
    }
}

void CheckHit()
{
    Rectangle c = cactus;

    for (int i = 0; i < cactusCount; i++)
    {
        c.x = cactus.x + i * CACTUS_GAP;

        if (CheckCollisionRecs(dino, c))
        {
            state = GAME_OVER;
        }
    }

    if (birdActive && CheckCollisionRecs(dino, bird))
    {
        state = GAME_OVER;
    }

    if (state == GAME_OVER)
    {
        SaveHighScore();
    }
}

void UpdateGame(float dt)
{
    UpdateClouds(dt);

    if (state == MENU)
    {
        if (IsKeyPressed(KEY_ENTER) || ButtonClicked(startButton))
        {
            ResetGame();
        }
        else if (IsKeyPressed(KEY_A) || ButtonClicked(aboutButton))
        {
            state = ABOUT;
        }
    }
    else if (state == ABOUT)
    {
        if (IsKeyPressed(KEY_B) || ButtonClicked(backButton))
        {
            state = MENU;
        }
    }
    else if (state == PLAYING)
    {
        UpdateDino(dt);
        UpdateCactus(dt);
        UpdateBird(dt);
        UpdateScore(dt);
        CheckHit();
    }
    else if (state == GAME_OVER)
    {
        if (IsKeyPressed(KEY_R) || ButtonClicked(restartButton))
        {
            ResetGame();
        }
        else if (IsKeyPressed(KEY_M) || ButtonClicked(menuButton))
        {
            state = MENU;
        }
    }
}

void DrawTextCenter(const char *text, int y, int size, Color color)
{
    int x = (WIDTH - MeasureText(text, size)) / 2;

    DrawText(text, x, y, size, color);
}

void DrawClouds()
{
    Color cloudColor = {226, 231, 237, 255};

    for (int i = 0; i < CLOUDS; i++)
    {
        DrawCircle(cloudX[i] + 20, cloudY[i] + 18, 14, cloudColor);
        DrawCircle(cloudX[i] + 40, cloudY[i] + 10, 20, cloudColor);
        DrawCircle(cloudX[i] + 62, cloudY[i] + 17, 15, cloudColor);
        DrawRectangle(cloudX[i] + 20, cloudY[i] + 18, 42, 14, cloudColor);
    }
}

void DrawDino()
{
    int leftLeg = 12;
    int rightLeg = 5;

    if (jumping)
    {
        leftLeg = 7;
        rightLeg = 7;
    }
    else if (legFrame == 1)
    {
        leftLeg = 5;
        rightLeg = 12;
    }

    DrawRectangle(dino.x, dino.y + 15, 38, 35, DARKGRAY);
    DrawRectangle(dino.x + 25, dino.y, 30, 25, DARKGRAY);
    DrawCircle(dino.x + 46, dino.y + 7, 3, WHITE);
    DrawRectangle(dino.x + 5, dino.y + 48, 10, leftLeg, DARKGRAY);
    DrawRectangle(dino.x + 25, dino.y + 48, 10, rightLeg, DARKGRAY);
}

void DrawCactus()
{
    for (int i = 0; i < cactusCount; i++)
    {
        float x = cactus.x + i * CACTUS_GAP;
        float y = cactus.y;

        DrawRectangle(x, y, 25, 55, GREEN);
        DrawRectangle(x - 10, y + 15, 10, 8, GREEN);
        DrawRectangle(x + 25, y + 30, 10, 8, GREEN);
    }
}

void DrawBird()
{
    Vector2 beak1 = {bird.x + 2, bird.y + 8};
    Vector2 beak2 = {bird.x - 10, bird.y + 12};
    Vector2 beak3 = {bird.x + 2, bird.y + 15};

    DrawEllipse(bird.x + 25, bird.y + 15, 22, 9, DARKGRAY);
    DrawCircle(bird.x + 8, bird.y + 10, 7, DARKGRAY);
    DrawTriangle(beak1, beak2, beak3, ORANGE);

    if (wingFrame == 0)
    {
        Vector2 wing1 = {bird.x + 45, bird.y - 5};
        Vector2 wing2 = {bird.x + 20, bird.y + 12};
        Vector2 wing3 = {bird.x + 30, bird.y + 12};

        DrawTriangle(wing1, wing2, wing3, DARKGRAY);
    }
    else
    {
        Vector2 wing1 = {bird.x + 20, bird.y + 15};
        Vector2 wing2 = {bird.x + 45, bird.y + 35};
        Vector2 wing3 = {bird.x + 30, bird.y + 15};

        DrawTriangle(wing1, wing2, wing3, DARKGRAY);
    }
}

void DrawMenu()
{
    DrawTextCenter("CHROME DINO RUNNER", 80, 40, DARKGRAY);
    DrawTextCenter("ENDLESS RUNNER GAME", 135, 20, GRAY);

    DrawRectangleRec(startButton, DARKGRAY);
    DrawTextCenter("START GAME", 194, 22, WHITE);

    DrawRectangleRec(aboutButton, GRAY);
    DrawTextCenter("ABOUT", 259, 22, WHITE);

    DrawTextCenter(TextFormat("HIGH SCORE: %04i", highScore), 368, 22, DARKGREEN);
    DrawTextCenter("ENTER = Start    A = About", 408, 18, GRAY);
}

void DrawAbout()
{
    DrawTextCenter("ABOUT", 25, 40, DARKGRAY);

    DrawTextCenter("Chrome Dino Runner is an endless runner game.", 85, 20, DARKGRAY);
    DrawTextCenter("Jump over the cactuses and stay away from the birds.", 112, 20, DARKGRAY);
    DrawTextCenter("The game gets faster as your score goes up!", 139, 20, DARKGRAY);

    DrawTextCenter("HOW TO PLAY", 182, 22, DARKGREEN);
    DrawTextCenter("SPACE = Jump  (hold it to jump higher)", 212, 18, GRAY);
    DrawTextCenter("R = Restart    M = Menu    ESC = Quit", 236, 18, GRAY);

    DrawTextCenter("GAME BUILT BY", 280, 18, GRAY);
    DrawTextCenter("Reduyan Ahammed Tonoy", 303, 30, MAROON);
    DrawTextCenter("Made with C and raylib", 345, 18, GRAY);

    DrawRectangleRec(backButton, DARKGRAY);
    DrawTextCenter("BACK (B)", 397, 22, WHITE);
}

void DrawPlaying()
{
    DrawDino();
    DrawCactus();

    if (birdActive)
    {
        DrawBird();
    }

    DrawText(TextFormat("SCORE: %04i", score), 650, 25, 25, DARKGRAY);
    DrawText(TextFormat("BEST: %04i", highScore), 650, 55, 20, GRAY);
}

void DrawGameOver()
{
    DrawText("GAME OVER", 325, 100, 45, RED);
    DrawText(TextFormat("YOUR SCORE: %04i", score), 340, 170, 25, DARKGRAY);
    DrawText(TextFormat("HIGH SCORE: %04i", highScore), 340, 205, 22, GRAY);

    DrawRectangleRec(restartButton, DARKGRAY);
    DrawText("RESTART", 395, 253, 22, WHITE);

    DrawRectangleRec(menuButton, MAROON);
    DrawText("MAIN MENU", 385, 318, 22, WHITE);

    DrawText("Press R to Restart", 350, 385, 18, GRAY);
}

void DrawGame()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawClouds();

    if (state != ABOUT)
    {
        DrawLine(0, GROUND, WIDTH, GROUND, DARKGRAY);
    }

    if (state == MENU)
    {
        DrawMenu();
    }
    else if (state == ABOUT)
    {
        DrawAbout();
    }
    else if (state == PLAYING)
    {
        DrawPlaying();
    }
    else if (state == GAME_OVER)
    {
        DrawGameOver();
    }

    EndDrawing();
}

int main()
{
    InitWindow(WIDTH, HEIGHT, "Chrome Dino Runner");
    SetTargetFPS(60);

    ChangeDirectory(GetApplicationDirectory());
    LoadHighScore();

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        UpdateGame(dt);
        DrawGame();
    }

    SaveHighScore();
    CloseWindow();

    return 0;
}
