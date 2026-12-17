#pragma once
#include "raylib.h"
#include <float.h>

struct Node
{
    int row, col;
    Vector2 position;
    float size;

    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY;

    bool blocked = false;

    Node* parent = nullptr;

    int step = -1;
    bool visited = false;

    float gCost = FLT_MAX;
    float hCost = FLT_MAX;
    float fCost = FLT_MAX;

    int weight = 1;

    Node(int r, int c, Vector2 pos, float s)
    {
        row = r;
        col = c;
        position = pos;
        size = s;
    }

    void DrawPath()
    {
        DrawRectangleV(position, Vector2{ size, size }, fillColor);
    }

    void Draw()
    {
        Color terrainColor = WHITE;

        switch (weight)
        {
        case 2:
            terrainColor = Color{ 255, 204, 204, 255 };
            break;

        case 3:
            terrainColor = Color{ 255, 153, 153, 255 };
            break;

        case 4:
            terrainColor = Color{ 255, 85, 85, 255 };
            break;

        case 5:
            terrainColor = Color{ 204, 0, 0, 255 };
            break;
        }

        DrawRectangleV(position, Vector2{ size, size }, terrainColor);

        DrawRectangleLines(position.x, position.y,
            size, size, outlineColor);
    }

    void Reset()
    {
        gCost = FLT_MAX;
        hCost = FLT_MAX;
        fCost = FLT_MAX;

        step = -1;
        parent = nullptr;
        visited = false;
    }

    bool AtTheSameSpot(const Node& other)
    {
        return row == other.row && col == other.col;
    }
};