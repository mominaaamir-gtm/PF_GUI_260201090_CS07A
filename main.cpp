//GUI Assignment
// Pixel Art of Sunflower
#include "raylib.h"
#include <string>
using namespace std;
const int ROWS = 24;
const int COLS = 24;
const int NUM_COLORS = 10;
const int CELL = 20;                 // size of one pixel cell (24 * 20 = 480)

// ----------- Artwork data: 2D array of color codes -----------
int art[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,0,0,0,0,0,3,3,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,3,3,3,3,8,2,3,3,3,3,0,0,0,1,1,0,0},
    {0,0,0,0,0,0,0,3,2,8,8,4,4,2,2,2,3,0,0,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,3,8,4,4,4,4,2,3,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,3,3,8,5,4,4,5,4,4,2,3,3,0,0,0,0,0,0},
    {0,0,0,0,0,0,3,2,2,4,4,4,4,4,4,2,2,3,0,0,0,0,0,0},
    {0,0,0,0,0,0,3,3,2,4,4,5,4,4,4,2,3,3,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,2,4,4,5,4,2,3,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,3,2,2,2,4,4,2,2,2,3,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,3,3,3,3,2,2,3,3,3,3,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,3,3,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,7,7,6,6,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,7,7,7,6,6,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,7,6,6,6,7,6,6,0,7,7,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,7,7,7,7,6,6,7,6,6,6,7,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,6,6,7,7,7,7,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,6,6,7,7,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0},
    {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9},
    {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9}
};

// ----------- Color legend names (1D string array) -----------
string colorNames[NUM_COLORS] = {
    "Blue", "White", "Yellow", "Orange", "Brown","Dark Brown",
     "Green", "Dark Green", "Light Yellow", "Soil Brown"
};

// ----------- Text data -----------
string title       = "Sunny Sunflower";
string theme       = "Theme: A tall sunflower under a bright blue sky";
string studentName = "Momina Aamir";
string regNo       = "260201090";
string section     = "CS07A";
string cardLabel   = "Sunflower art";

int counts[NUM_COLORS];              // filled dynamically by scanning art[][]

// switch-based color mapper
Color getColor(int code)
{
    switch (code)
    {
        case 0:  return {100, 175, 235, 255};  // sky blue
        case 1:  return {255, 255, 255, 255};  // cloud white
        case 2:  return {255, 205, 20, 255};   // sunflower yellow
        case 3:  return {245, 130, 20, 255};   // petal orange
        case 4:  return {120, 70, 30, 255};    // seed brown
        case 5:  return {65, 35, 15, 255};
        case 6:  return {80, 180, 70, 255};    // stem green
        case 7:  return {20, 95, 40, 255};     // leaf dark green
        case 8:  return {255, 240, 150, 255};  // pale yellow
        case 9:  return {110, 75, 50, 255};    // soil brown
        default: return {255, 0, 255, 255};    // error color
    }
}

// count every color by scanning the 2D array (no hardcoded counts)
void countPixels()
{
    for (int c = 0; c < NUM_COLORS; c++)
        counts[c] = 0;

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            counts[art[r][c]]++;
}

// draws a border that is "thick" pixels wide (drawn inward)
void drawBorder(int x, int y, int w, int h, int thick, Color col)
{
    for (int i = 0; i < thick; i++)
        DrawRectangleLines(x + i, y + i, w - 2 * i, h - 2 * i, col);
}

int main()
{
    const int WIN_W = 900;
    const int WIN_H = 720;

    InitWindow(WIN_W, WIN_H, "Pixel Art Gallery Card");
    SetTargetFPS(60);

    countPixels();

    // summary stats
    int totalCells = ROWS * COLS;
    int artworkPixels = totalCells - counts[0];
    int colorsUsed = 0;
    for (int c = 0; c < NUM_COLORS; c++)
        if (counts[c] > 0)
            colorsUsed++;

    // ----------- Box layout calculations -----------
    int margin = 10;                                 // outer frame inset
    int pad = 20;                                    // padding inside frame
    int innerX = margin + pad;                       // 30
    int innerW = WIN_W - 2 * (margin + pad);         // 840

    int headerY = margin + pad;                      // 30
    int headerH = 70;

    int bodyY = headerY + headerH + 15;              // 115
    int canvasW = COLS * CELL + 20;                  // 500
    int canvasH = ROWS * CELL + 20;                  // 500
    int legendX = innerX + canvasW + 15;             // 545
    int legendW = innerW - canvasW - 15;             // 325

    int footerY = bodyY + canvasH + 15;              // 630
    int footerH = 60;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground({245, 240, 225, 255});

        // 1. Outer frame
        drawBorder(margin, margin, WIN_W - 2 * margin, WIN_H - 2 * margin, 4, {60, 35, 25, 255});

        // 2. Header box
        DrawRectangle(innerX, headerY, innerW, headerH, {255, 250, 235, 255});
        drawBorder(innerX, headerY, innerW, headerH, 3, BLACK);
        DrawText(title.c_str(), innerX + 20, headerY + 10, 32, {150, 30, 30, 255});
        DrawText(theme.c_str(), innerX + 20, headerY + 46, 18, DARKGRAY);

        // 3. Pixel art canvas box
        DrawRectangle(innerX, bodyY, canvasW, canvasH, WHITE);
        drawBorder(innerX, bodyY, canvasW, canvasH, 3, BLACK);
        int gridX = innerX + 10;
        int gridY = bodyY + 10;
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                int px = gridX + c * CELL;
                int py = gridY + r * CELL;
                DrawRectangle(px, py, CELL, CELL, getColor(art[r][c]));
                DrawRectangleLines(px, py, CELL, CELL, {0, 0, 0, 70});  // visible cell border
            }
        }

        // 4. Color legend & stats box
        DrawRectangle(legendX, bodyY, legendW, canvasH, {255, 250, 235, 255});
        drawBorder(legendX, bodyY, legendW, canvasH, 3, BLACK);
        DrawText("COLOR LEGEND", legendX + 15, bodyY + 12, 22, BLACK);

        for (int i = 0; i < NUM_COLORS; i++)
        {
            int rowY = bodyY + 45 + i * 30;
            DrawRectangle(legendX + 15, rowY, 22, 22, getColor(i));
            DrawRectangleLines(legendX + 15, rowY, 22, 22, BLACK);
            string line = to_string(i) + "  " + colorNames[i];
            DrawText(line.c_str(), legendX + 48, rowY + 3, 17, BLACK);
            string cnt = to_string(counts[i]);
            DrawText(cnt.c_str(), legendX + legendW - 50, rowY + 3, 17, {150, 30, 30, 255});
        }

        int sumY = bodyY + 45 + NUM_COLORS * 30 + 15;
        DrawLine(legendX + 15, sumY - 8, legendX + legendW - 15, sumY - 8, BLACK);
        string s1 = "Total Cells: " + to_string(totalCells);
        string s2 = "Artwork Pixels: " + to_string(artworkPixels);
        string s3 = "Colors Used: " + to_string(colorsUsed);
        DrawText(s1.c_str(), legendX + 15, sumY + 5, 18, BLACK);
        DrawText(s2.c_str(), legendX + 15, sumY + 33, 18, BLACK);
        DrawText(s3.c_str(), legendX + 15, sumY + 61, 18, BLACK);

        // 5. Footer box
        DrawRectangle(innerX, footerY, innerW, footerH, {255, 250, 235, 255});
        drawBorder(innerX, footerY, innerW, footerH, 3, BLACK);
        string f1 = "Name: " + studentName + "   |   Reg No: " + regNo + "   |   Section: " + section;
        DrawText(f1.c_str(), innerX + 20, footerY + 10, 18, BLACK);
        DrawText(cardLabel.c_str(), innerX + 20, footerY + 34, 16, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
