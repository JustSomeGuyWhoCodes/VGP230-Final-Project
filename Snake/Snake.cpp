#include "Snake.h"
#include "raylib.h"
#include <queue>
#include <algorithm>
#include <iostream>
#include <cmath>

void Snake::Die()
{
    isDead = true;
}

void Snake::SpawnFruit(Piece& fruitToSpawn, const Piece& fruitThatExists)
{
    fruitToSpawn.isActive = false;

    int totalTiles = (maxRow + 1) * (maxCol + 1);
    int availableTiles = totalTiles - (int)player.size();

    if (fruitThatExists.isActive)
    {
        availableTiles--;
    }

    if (availableTiles <= 0)
    {
        return;
    }

    bool isAcceptable = false;

    while (!isAcceptable)
    {
        fruitToSpawn.position = indexToScreen(true);

        if (fruitThatExists.isActive &&
            fruitToSpawn.position == fruitThatExists.position)
        {
            continue;
        }

        isAcceptable = true;

        for (const Piece& p : player)
        {
            if (fruitToSpawn.position == p.position)
            {
                isAcceptable = false;
                break;
            }
        }
    }

    fruitToSpawn.isActive = true;
}

void Snake::Main()
{
    InitWindow(screenWidth, screenHeight + UI_HEIGHT, "Snake Game");
    SetTargetFPS(60);

    Start();

    isDead = false;
    speed = { 0, 0 };

    while (!WindowShouldClose() && !IsKeyPressed(KEY_Q))
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        Update();

        EndDrawing();
    }

    CloseWindow();
}

void Snake::Start()
{
    player.clear();

    djkTracedPath.clear(); // technically doesnt matter as we clear djkTracedPath anyways before calculating a new path and the old pointers wont be accessed, but we do it to visually demonstrate the game starting at 0 again

    isDead = false;
    isPaused = false;
    isAIActive = false;

    aiTimer = 0.0f; // this technically doesnt matter as we set the timer to 10 when an ai fruit is eaten and this only goes down once isAIActive is true which happens inside eating a ai fruit, but setting it to 0 just visually helps understand we are starting over the game from 0 even if it doesnt do anything

    score = 0;
    frameCount = 0;
    speed = Vector2{ 0, 0 };

    GenerateGrid();

    for (int i = 0; i < HOTZONE_COUNT; i++)
    {
        int peakRow = GetRandomValue(0, maxRow);
        int peakCol = GetRandomValue(0, maxCol);

        GenerateHotzone(peakRow, peakCol);
    }

    Piece head;
    head.color = DARKBLUE;

    Vector2 randomPosition = indexToScreen(true);

    head.position = randomPosition;
    player.push_back(head);

    fruit.color = YELLOW;
    powerupFruit.color = PURPLE;

    fruit.isActive = false;
    powerupFruit.isActive = false;

    SpawnFruit(fruit, powerupFruit);
    SpawnFruit(powerupFruit, fruit);
}

void Snake::GenerateGrid()
{
    grid.clear();

    for (int i = 0; i <= maxRow; i++)
    {
        vector<Node> row;

        for (int j = 0; j <= maxCol; j++)
        {
            Node node(i, j, indexToScreen(false, i, j), TILE_SIZE);

            row.push_back(node);
        }

        grid.push_back(row);
    }
}

bool Snake::IsOutsideGrid(int row, int col)
{
    return row > maxRow || row < 0 ||
        col > maxCol || col < 0;
}

void Snake::GenerateHotzone(int peakRow, int peakCol)
{
    int radius = HOTZONE_RADIUS;

    for (int i = peakRow - radius; i <= peakRow + radius; i++)
    {
        for (int j = peakCol - radius; j <= peakCol + radius; j++)
        {
            if (IsOutsideGrid(i, j))
            {
                continue;
            }

            int rowDistance = std::abs(peakRow - i);
            int colDistance = std::abs(peakCol - j);

            int distance = std::max(rowDistance, colDistance);

            int weight = 5 - distance;

            if (weight <= 0)
            {
                weight = 1;
            }

            grid[i][j].weight = std::max(grid[i][j].weight, weight);
        }
    }
}

void Snake::DrawGrid()
{
    for (auto& currentRow : grid)
    {
        for (auto& node : currentRow)
        {
            node.Draw();
        }
    }
}

void Snake::DrawUI()
{
    DrawRectangle(0, 0, screenWidth, UI_HEIGHT, DARKGRAY);

    DrawText(
        isAIActive ? TextFormat("Mode: AI | Time Remaining: %.1f", aiTimer)
        : "Mode: Human",
        10, 15, 30, WHITE
    );

    DrawText(TextFormat("Score: %i", score),
        screenWidth / 2, 15, 30, WHITE);

    Color weightColors[5] = {
        WHITE,
        Color{ 255, 204, 204, 255 },
        Color{ 255, 153, 153, 255 },
        Color{ 255, 85, 85, 255 },
        Color{ 204, 0, 0, 255 }
    };

    DrawText("Cost:", screenWidth - 300, 20, 20, WHITE);

    for (int i = 0; i < 5; i++)
    {
        int x = screenWidth - 230 + i * 40;

        DrawRectangle(x, 15, 30, 30, weightColors[i]);

        // calculating spacing and where to write number in box for weighted legend
        const char* number = TextFormat("%i", i + 1); // function returns const char* so variable we put it into needs to be const* char

        int textWidth = MeasureText(number, 20);
        int emptySpace = (30 - textWidth) / 2; // we calculate the total empty space then divide by two so we can put half of it on the right and ignore the other half as theoretically it kinda goes on the right, this calculation gives us the space on the left so we can center it

        DrawText(number, x + emptySpace,
            20, 20, BLACK);
    }
}

vector<Node*> Snake::GetNeighbors(Node* current)
{
    vector<Node*> neighbors;

    auto AddNeighbor = [&](int row, int col)
        {
            if (!IsOutsideGrid(row, col))
            {
                neighbors.push_back(&grid[row][col]);
            }
        };

    AddNeighbor(current->row - 1, current->col);
    AddNeighbor(current->row + 1, current->col);
    AddNeighbor(current->row, current->col - 1);
    AddNeighbor(current->row, current->col + 1);

    return neighbors;
}

void Snake::DJK(Node* start, Node* end)
{
    djkTracedPath.clear();

    for (auto& row : grid)
    {
        for (auto& node : row)
        {
            node.Reset();
        }
    }

    auto Compare = [](std::pair<Node*, float> a, std::pair<Node*, float> b)
        {
            return a.second > b.second;
        };

    std::priority_queue<
        std::pair<Node*, float>,
        vector<std::pair<Node*, float>>,
        decltype(Compare)
    > openSet(Compare);

    start->step = 0;
    start->gCost = 0;

    std::pair<Node*, float> entry(start, start->gCost);
    openSet.push(entry);

    while (!openSet.empty())
    {
        std::pair<Node*, float> currentPairing = openSet.top();

        Node* current = currentPairing.first;

        openSet.pop();

        if (current->visited)
        {
            continue;
        }

        current->visited = true;

        if (current->AtTheSameSpot(*end))
        {
            while (current != start)
            {
                djkTracedPath.push_back(current);
                current = current->parent;
            }

            std::reverse(djkTracedPath.begin(), djkTracedPath.end());

            return;
        }

        for (Node* neighbor : GetNeighbors(current))
        {
            if (neighbor->visited || neighbor->blocked)
            {
                continue;
            }

            float tentativeCost = current->gCost + neighbor->weight;

            if (tentativeCost < neighbor->gCost)
            {
                neighbor->gCost = tentativeCost;
                neighbor->parent = current;
                neighbor->step = current->step + 1;

                std::pair<Node*, float> entry(neighbor, neighbor->gCost);

                openSet.push(entry);
            }
        }
    }

    std::cout << "No viable path for Dijkstra\n";
}

void Snake::UpdateBlockedNodes()
{
    for (auto& row : grid)
    {
        for (auto& node : row)
        {
            node.blocked = false;
        }
    }

    for (int i = 1; i < player.size(); i++)
    {
        tuple<int, int> bodyIndex = screenToIndex(player[i].position);

        grid[get<0>(bodyIndex)][get<1>(bodyIndex)].blocked = true;
    }
}

void Snake::FindPath()
{
    djkTracedPath.clear();

    UpdateBlockedNodes();

    if (!fruit.isActive)
    {
        return;
    }

    tuple<int, int> headIndex = screenToIndex(player[0].position);
    tuple<int, int> fruitIndex = screenToIndex(fruit.position);

    Node* start = &grid[get<0>(headIndex)][get<1>(headIndex)];
    Node* end = &grid[get<0>(fruitIndex)][get<1>(fruitIndex)];

    DJK(start, end);
}

void Snake::CalculateAIMovement()
{
    FindPath();

    if (!djkTracedPath.empty())
    {
        speed = djkTracedPath[0]->position - player[0].position;

        return;
    }

    tuple<int, int> headIndex = screenToIndex(player[0].position);

    Node* head = &grid[get<0>(headIndex)][get<1>(headIndex)];

    for (Node* neighbor : GetNeighbors(head))
    {
        if (!neighbor->blocked)
        {
            speed = neighbor->position - player[0].position;

            return;
        }
    }

    Die();
}

void Snake::Update()
{
    DrawUI();

    if (isDead)
    {
        DrawText("GAME OVER", screenWidth / 2 - 150,
            screenHeight / 2 - 25, 50, RED);

        DrawText("Press R to restart or Q to quit",
            screenWidth / 2 - 200, screenHeight / 2 + 40, 25, BLACK);

        if (IsKeyPressed(KEY_R))
        {
            Start();
        }

        return;
    }

    if (IsKeyPressed(KEY_P))
    {
        isPaused = !isPaused;
    }

    if (isPaused)
    {
        DrawGrid();

        for (Piece p : player)
        {
            p.Draw();
        }

        fruit.Draw();
        powerupFruit.Draw();

        DrawText("PAUSED", screenWidth / 2 - 100,
            screenHeight / 2 - 25, 50, RED);

        return;
    }

    if (isAIActive)
    {
        aiTimer -= GetFrameTime();

        if (aiTimer <= 0)
        {
            isAIActive = false;
            aiTimer = 0.0f;
        }
    }

    frameCount++;

    if (!isAIActive)
    {
        if (IsKeyPressed(KEY_DOWN) && speed.y == 0)
            speed = { 0, TILE_SIZE };

        if (IsKeyPressed(KEY_UP) && speed.y == 0)
            speed = { 0, -TILE_SIZE };

        if (IsKeyPressed(KEY_RIGHT) && speed.x == 0)
            speed = { TILE_SIZE, 0 };

        if (IsKeyPressed(KEY_LEFT) && speed.x == 0)
            speed = { -TILE_SIZE, 0 };
    }

    if (frameCount % 20 == 0)
    {
        if (isAIActive)
        {
            CalculateAIMovement();

            if (isDead)
            {
                return;
            }
        }

        Vector2 nextPosition = player[0].position + speed;

        if (nextPosition.x < min.x ||
            nextPosition.y < min.y ||
            nextPosition.x + TILE_SIZE > max.x ||
            nextPosition.y + TILE_SIZE > max.y)
        {
            TraceLog(LOG_INFO, "Died from border collision");

            Die();
            return;
        }

        Vector2 previousTailPosition = player[player.size() - 1].position;

        for (int i = player.size() - 1; i > 0; i--)
        {
            player[i].position = player[i - 1].position;
        }

        player[0].position += speed;

        for (int i = 1; i < player.size(); i++)
        {
            if (player[0].position == player[i].position)
            {
                TraceLog(LOG_INFO, "Died from self collision");

                Die();
                return;
            }
        }

        if (fruit.isActive &&
            player[0].position == fruit.position)
        {
            Piece tail;
            tail.color = BLUE;
            tail.position = previousTailPosition;

            player.push_back(tail);

            score++;

            SpawnFruit(fruit, powerupFruit);
        }

        if (powerupFruit.isActive &&
            player[0].position == powerupFruit.position)
        {
            Piece tail;
            tail.color = BLUE;
            tail.position = previousTailPosition;

            player.push_back(tail);

            score++;

            isAIActive = true;
            aiTimer = 10.0f;

            SpawnFruit(powerupFruit, fruit);
        }
    }

    DrawGrid();

    if (isAIActive)
    {
        for (Node* node : djkTracedPath)
        {
            DrawRectangleV(node->position,
                Vector2{ node->size, node->size }, djkColor);
        }
    }

    for (Piece p : player)
    {
        p.Draw();
    }

    fruit.Draw();
    powerupFruit.Draw();
}