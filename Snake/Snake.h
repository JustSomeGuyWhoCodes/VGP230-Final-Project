#pragma once
#include "raylib.h"
#include "raymath.h"
#include "Node.h"
#include <utility>
#include <vector>
#include <tuple>

using namespace std;

class Snake
{
public:

#define TILE_SIZE 150
#define HOTZONE_COUNT 2
#define HOTZONE_RADIUS 3
#define UI_HEIGHT 60

    static const int screenWidth = 1400;
    static const int screenHeight = 800;

    Vector2 borderGap = Vector2{
        screenWidth % TILE_SIZE,
        screenHeight % TILE_SIZE
    };

    int maxRow = (screenHeight / TILE_SIZE) - 1;
    int maxCol = (screenWidth / TILE_SIZE) - 1;

    Vector2 min = Vector2{
        borderGap.x / 2,
        (borderGap.y / 2) + UI_HEIGHT
    };

    Vector2 max = Vector2{
        screenWidth - borderGap.x / 2,
        (screenHeight - borderGap.y / 2) + UI_HEIGHT
    };

    Vector2 indexToScreen(bool random = false, int r = -1, int c = -1)
    {
        tuple<int, int> rowCol{ 0, 0 };

        if (random)
        {
            get<0>(rowCol) = GetRandomValue(0, maxRow);
            get<1>(rowCol) = GetRandomValue(0, maxCol);
        }
        else
        {
            get<0>(rowCol) = r;
            get<1>(rowCol) = c;
        }

        if (get<0>(rowCol) > maxRow ||
            get<1>(rowCol) > maxCol ||
            get<0>(rowCol) < 0 ||
            get<1>(rowCol) < 0)
        {
            return Vector2{ 0, 0 };
        }

        float x = min.x + get<1>(rowCol) * TILE_SIZE;
        float y = min.y + get<0>(rowCol) * TILE_SIZE;

        return Vector2{ x, y };
    }

    tuple<int, int> screenToIndex(Vector2 position)
    {
        int row = (position.y - min.y) / TILE_SIZE;
        int col = (position.x - min.x) / TILE_SIZE;

        return tuple<int, int>{ row, col };
    }

    struct Piece
    {
        Vector2 position;

        Vector2 size = Vector2{ TILE_SIZE, TILE_SIZE };

        Color color;

        bool isActive = true;

        void Draw()
        {
            if (isActive)
            {
                DrawRectangleV(position, size, color);
            }
        }
    };

    vector<vector<Node>> grid;
    vector<Piece> player;

    Vector2 speed = Vector2{ 0, TILE_SIZE };

    int frameCount = 0;
    int score = 0;

    Piece fruit;
    Piece powerupFruit;

    bool isDead = false;
    bool isPaused = false;
    bool isAIActive = false;

    float aiTimer = 0.0f;

    vector<Node*> djkTracedPath;

    Color djkColor = { 255, 165, 0, 100 };

    void Die();

    void SpawnFruit(Piece& fruitToSpawn,
        const Piece& fruitThatExists);

    void Main();
    void Start();
    void Update();

    void GenerateGrid();
    void GenerateHotzone(int peakRow, int peakCol);

    bool IsOutsideGrid(int row, int col);

    void DrawGrid();
    void DrawUI();

    vector<Node*> GetNeighbors(Node* current);

    void DJK(Node* start, Node* end);

    void UpdateBlockedNodes();
    void FindPath();
    void CalculateAIMovement();
};