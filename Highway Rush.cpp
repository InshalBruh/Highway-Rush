// M. Inshal Ghaffar - 26L-0550
// Meeraab Malik - 26L-0595
// Abbas Ali Rizvi - 26L-0563

#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>                         // sqrt() for the round sun on the menu
#include <fstream>                       // ifstream / ofstream for saving the high scores
#include "myconsole.h"
#include "mygraphics.h"


using namespace std;

const int lanes = 3;     // can be changed
const int block = 10;    // 1 block equals 10 pixels
const int divider = 2;
const int border = 2;
const int laneW = 14; //blocks
const int spriteH = 10; //size in blocks
const int spriteW = 8;  //again size in blocks
const int fuelBarW = 200; // pixels
const int fuelBarH = 24;  // pixels
int roadH = 60; //blocks and we can also call em rows
const int roadW = (2 * border) + (lanes * laneW) + ((lanes - 1) * divider); //simple calculation so the width is constant betweent the lanes


int roadTop = 20; // Leaves a bit of space from the top
int roadLeft = 300; // space from left of the console
int carBody = 20;
int bestScore = 0;
int winW = 1366, winH = 690;       // window size in pixels (main fills these in)

const COLORREF cBLACK = RGB(0, 0, 0);
const COLORREF cWHITE = RGB(255, 255, 255);
const COLORREF cRED = RGB(230, 50, 50);
const COLORREF cGREEN = RGB(50, 200, 90);
const COLORREF cYELLOW = RGB(250, 210, 50);
const COLORREF cGREY = RGB(150, 150, 150);


int carSprite[spriteH][spriteW] = { // these were first worked out on paper with different colour combos
    { 0, 4, 1, 1, 1, 1, 4, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 0 },
    { 3, 1, 2, 2, 2, 2, 1, 3 },
    { 3, 1, 1, 1, 1, 1, 1, 3 },
    { 0, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 1, 1, 1, 1, 1, 1, 0 },
    { 3, 1, 2, 2, 2, 2, 1, 3 },
    { 3, 1, 1, 1, 1, 1, 1, 3 },
    { 0, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 5, 1, 1, 1, 1, 5, 0 },
};

int fuelSprite[spriteH][spriteW] = {
    { 0, 0, 9, 9, 0, 0, 0, 0 },
    { 0, 8, 8, 8, 8, 8, 8, 0 },
    { 8, 8, 8, 8, 8, 8, 8, 8 },
    { 8, 8, 2, 2, 2, 2, 8, 8 },
    { 8, 8, 2, 8, 8, 8, 8, 8 },
    { 8, 8, 2, 2, 2, 8, 8, 8 },
    { 8, 8, 2, 8, 8, 8, 8, 8 },
    { 8, 8, 2, 8, 8, 8, 8, 8 },
    { 8, 8, 8, 8, 8, 8, 8, 8 },
    { 0, 8, 8, 8, 8, 8, 8, 0 }
};

int obstacleSprite[spriteH][spriteW] = {
    { 0, 6, 6, 6, 6, 6, 6, 0 },
    { 3, 6, 6, 6, 6, 6, 6, 3 },
    { 3, 6, 2, 2, 2, 2, 6, 3 },
    { 0, 6, 2, 2, 2, 2, 6, 0 },
    { 0, 6, 6, 6, 6, 6, 6, 0 },
    { 0, 6, 6, 6, 6, 6, 6, 0 },
    { 3, 6, 7, 7, 7, 7, 6, 3 },
    { 3, 6, 7, 7, 7, 7, 6, 3 },
    { 0, 6, 6, 6, 6, 6, 6, 0 },
    { 0, 4, 6, 6, 6, 6, 4, 0 }
};


COLORREF colourOf(int code)
{
    switch (code)
    {
    case 0:  return RGB(45, 45, 50);        // road
    case 2:  return RGB(150, 210, 255);     // windows
    case 3:  return RGB(15, 15, 15);        // tyres
    case 4:  return RGB(255, 235, 90);      // headlights
    case 5:  return RGB(230, 40, 40);       // tail lights
    case 6:  return RGB(215, 45, 45);       // red body
    case 7:  return RGB(130, 20, 20);       // dark red
    case 8:  return RGB(50, 180, 80);       // green can
    case 9:  return RGB(160, 240, 170);     // light green
    case 10: return RGB(235, 235, 235);     // road border
    case 11: return RGB(150, 150, 150);     // lane divider
    case 12: return RGB(255, 40, 40);       // road edge: crash flash
    case 13: return RGB(60, 255, 100);      // road edge: pickup flash
    case 20: return RGB(50, 100, 230);      // car: blue
    case 21: return RGB(40, 200, 200);      // car: cyan
    case 22: return RGB(200, 60, 200);      // car: magenta
    case 23: return RGB(240, 200, 40);      // car: yellow
    default: return RGB(255, 0, 255);
    }
}

// Draws the sprite one block at a time, using its colour-code array.
void drawSprite(int art[spriteH][spriteW], int x, int y) {
    for (int i = 0; i < spriteH; i++) {
        int top = y + i * block;
        if (top >= roadTop && top + block <= roadTop + roadH * block) {
            for (int j = 0; j < spriteW; j++)
            {
                int code = art[i][j];
                if (code != 0)
                {
                    if (code == 1)
                        code = carBody;

                    COLORREF c = colourOf(code);

                    myRect(x + j * block, top,
                        x + (j + 1) * block, top + block, c, c);
                }
            }
        }
    }
}


// Draws the asphalt, outer borders, and dashed lane dividers.
void drawRoad() {

    COLORREF asphalt = colourOf(0);

    myRect(roadLeft, roadTop, roadLeft + roadW * block, roadTop + roadH * block, asphalt, asphalt);

    COLORREF edge = colourOf(10);
    myRect(roadLeft, roadTop, roadLeft + border * block, roadTop + roadH * block, edge, edge);
    myRect(roadLeft + (roadW - border) * block, roadTop,
        roadLeft + roadW * block, roadTop + roadH * block, edge, edge);


    COLORREF line = colourOf(11);
    for (int d = 1; d < lanes; d++)
    {
        int col = border + d * laneW + (d - 1) * divider;
        int x = roadLeft + col * block;
        for (int r = 0; r < roadH; r++)
            if (r % 8 < 4)
                myRect(x, roadTop + r * block, x + divider * block, roadTop + (r + 1) * block, line, line);
    }
}

int laneX(int lane)
{
    int col = border + lane * (laneW + divider) + (laneW - spriteW) / 2;
    return roadLeft + col * block;
}

int rowY(int row)
{
    return roadTop + row * block;
}




// fuel acts as the fuel percentage which is set to 100
void drawFuelBar(int x, int y, int fuel)
{
    int filled = fuel * fuelBarW / 100;
    COLORREF col = cGREEN;
    if (fuel <= 50) col = cYELLOW;
    if (fuel <= 25) col = cRED;

    myRect(x - 3, y - 3, x + fuelBarW + 3, y + fuelBarH + 3, cWHITE, cBLACK);
    if (filled > 0)
        myRect(x, y, x + filled, y + fuelBarH, col, col);
    if (filled < fuelBarW)
        myRect(x + filled, y, x + fuelBarW, y + fuelBarH, cBLACK, cBLACK);
}

// bg = background colour behind the text (black by default, the HUD passes the panel colour)
void drawNumber(int x, int y, const char label[], int num, COLORREF colour, COLORREF bg = cBLACK)
{
    char text[20];
    int n = 0;
    for (int i = 0; label[i] != '\0' && n < 19; i++)
        text[n++] = label[i];

    char digits[12];
    int d = 0;
    if (num <= 0) digits[d++] = '0';
    while (num > 0 && d < 11)
    {
        digits[d++] = (char)('0' + num % 10);
        num = num / 10;
    }
    while (d > 0 && n < 19)
        text[n++] = digits[--d];

    while (n < 19) text[n++] = ' ';
    text[19] = '\0';
    myDrawText(x, y, 16, text, colour, bg);
}

void drawText(int x, int y, const char s[], COLORREF colour, int ht, COLORREF bg = cBLACK)
{
    char text[20];
    int n = 0;
    for (int i = 0; s[i] != '\0' && n < 19; i++) text[n++] = s[i];
    while (n < 19) text[n++] = ' ';       // spaces wipe old text
    text[19] = '\0';
    myDrawText(x, y, ht, text, colour, bg);
}

// The road is kept as a grid of colour codes. Each frame we build the new picture in
// cur[][], compare it with shown[][] (what is on screen) and redraw ONLY the blocks that changed.
const int MAX_ROWS = 120;           // most rows the road can have
int cur[MAX_ROWS][roadW];           // what the road should look like this frame
int shown[MAX_ROWS][roadW];         // what is on the screen right now
int dashOffset = 0;                 // grows so the lane dashes scroll

int flashTimer = 0;                 // frames left of the road-edge flash
int flashCode = 10;                 // 12 = red (crash), 13 = green (pickup)
int blinkTimer = 0;                 // frames left of the car blinking after a hit

void invalidateScreen()             // forget what is on screen -> everything gets redrawn once
{
    for (int r = 0; r < MAX_ROWS; r++)
        for (int c = 0; c < roadW; c++)
            shown[r][c] = -1;       // -1 is no colour code, so every block counts as "changed"
}

void buildRoad()                    // empty road into cur[][]: asphalt, white edges, dashes
{
    int phase = dashOffset % 8;
    for (int r = 0; r < roadH; r++)
    {
        for (int c = 0; c < roadW; c++)
        {
            int code = 0;                                   // asphalt
            if (c < border || c >= roadW - border)
                code = (flashTimer > 0) ? flashCode : 10;   // white edge (or flash colour)
            else
            {
                for (int d = 1; d < lanes; d++)
                {
                    int col = border + d * laneW + (d - 1) * divider;
                    if (c >= col && c < col + divider && (r + 8 - phase) % 8 < 4)
                        code = 11;                          // lane dash
                }
            }
            cur[r][c] = code;
        }
    }
}

// copies a sprite into cur[][]. row = the sprite's TOP row (can be negative or past the bottom)
void stampSprite(int art[spriteH][spriteW], int lane, int row, int bodyCode) {
    int col = border + lane * (laneW + divider) + (laneW - spriteW) / 2;

    for (int i = 0; i < spriteH; i++)
    {
        int r = row + i;

        if (r >= 0 && r < roadH)  //if off the road: skip
        {
            for (int j = 0; j < spriteW; j++)
            {
                int code = art[i][j];

                if (code != 0)   //see-through
                {
                    if (code == 1)
                        code = bodyCode;   //car body color

                    cur[r][col + j] = code;
                }
            }
        }
    }
}


void renderRoad()                   // draws only the blocks that differ from the screen
{
    for (int r = 0; r < roadH; r++)
        for (int c = 0; c < roadW; c++)
            if (cur[r][c] != shown[r][c])
            {
                COLORREF col = colourOf(cur[r][c]);
                int x = roadLeft + c * block;
                int y = roadTop + r * block;
                myRect(x, y, x + block, y + block, col, col);
                shown[r][c] = cur[r][c];
            }
}


const int MAX_OBJECTS = 10;   // change 10 to whatever we choose as the max number of objects displayed at one point

// const int SPRITE_HEIGHT=? // to be mentioned by meeraab

// NOTES FOR INSHAL AND MEERAAB
// Object refers to fuel or obstacles

int objRow[MAX_OBJECTS];
int objLane[MAX_OBJECTS];
int objType[MAX_OBJECTS];
int carRow;
int carLane = 1;
bool objActive[MAX_OBJECTS];

void clearObjects() {        // clears objects at the start of the game so theres no object first
    for (int i = 0; i < MAX_OBJECTS; i++) {
        objActive[i] = false;
    }
}

// Objects are placed above the road and assigned a random lane and type.
void spawnObject() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objActive[i] == false) {
            objRow[i] = -spriteH;         //spawns objects above the road so it feels like theyre coming down instead of abruptly spawning them at the top edge of road
            objLane[i] = (rand() % 3);
            if (rand() % 4 == 0)
                objType[i] = 1;      // fuel
            else
                objType[i] = 2;      // obstacle
            //basically 1 in 4 is fuel

            objActive[i] = true;
            return;
        }
    }
}

void drawObjects() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objActive[i] == true) {
            int x = laneX(objLane[i]);
            int y = rowY(objRow[i]);

            if (objType[i] == 1)
                drawSprite(fuelSprite, x, y);

            else if (objType[i] == 2)
                drawSprite(obstacleSprite, x, y);
        }
    }
}

void stampObjects()                 // like drawObjects, but puts them into the grid instead of the screen
{
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objActive[i] == true) {
            if (objType[i] == 1)
                stampSprite(fuelSprite, objLane[i], objRow[i], 20);
            else
                stampSprite(obstacleSprite, objLane[i], objRow[i], 20);
        }
    }
}

int objectSpeed = 3;

void moveObjects() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objActive[i] == true) {
            objRow[i] += objectSpeed;

            if (objRow[i] >= roadH) {       // when object row becomes greater than road height, it goes out of the screen
                objActive[i] = false;
            }
        }

    }
}

// Handles lane movement and up/down movement of the car.
void moveCar(int key) {
    if (key == LEFTKEY && carLane > 0)
        carLane--;
    else if (key == RIGHTKEY && carLane < 2)
        carLane++;
    else if (key == UPKEY && carRow > 0)
        carRow -= 5;
    else if (key == DOWNKEY && carRow < roadH - spriteH)
        carRow += 5;
    if (carRow < 0)
        carRow = 0;
    if (carRow > roadH - spriteH)
        carRow = roadH - spriteH;
}


void generateMap() {  //
    static int travelled = 0;
    travelled += objectSpeed;
    if (travelled >= 30) {
        travelled = 0;
        spawnObject();
    }
}


int fuel = 100;
int score = 0;

int insultTimer = 0, insultIndex = 0;
char insults[6][2][20] = {
    { "Kya kar rahe ho?", "Gaari seekh lo!"    },
    { "Andhe ho kya?",    "Samne dekho!"       },
    { "Wah ustaad wah!",  "Licence kahan hai?" },
    { "Bhai tameez se!",  "Brake bhi hota hai" },
    { "Gaari ya dabba?",  "Sab theek hai?"     },
    { "Aankhein kholo!",  "Road ghar nahi hai" }
};

// ---- sounds: Beep(frequency, milliseconds). Beep pauses the game while it plays, so in-game sounds are tiny ----
bool soundOn = true;                // M key switches sound on/off
void playPickupSound() { if (soundOn) Beep(1200, 40); }
void playCrashSound() { if (soundOn) Beep(180, 90); }
void playLowFuelSound() { if (soundOn) Beep(700, 30); }
void playLevelUpSound() { if (soundOn) { Beep(800, 40); Beep(1000, 40); } }
void playMenuMoveSound() { if (soundOn) Beep(600, 15); }
void playMenuSelectSound() { if (soundOn) Beep(900, 60); }
void playWinSound() { if (soundOn) { Beep(523, 200); Beep(659, 200); Beep(784, 200); Beep(1047, 500); } }
void playLoseSound() {
    if (soundOn)
    {
        Beep(400, 400); Beep(300, 400); Beep(200, 700);
    }
}



// Checks whether an active object overlaps the player car in the same lane.
void checkCollision() {
    for (int i = 0;i < MAX_OBJECTS;i++) {
        if (objActive[i] == true) {
            if (objRow[i] < carRow + spriteH && carRow < objRow[i] + spriteH && objLane[i] == carLane) { //collision detection
                if (objType[i] == 1) {  //fuel tank 
                    fuel = fuel + 20;

                    if (fuel > 100)
                        fuel = 100;
                    flashCode = 13; flashTimer = 4;      // green flash on the road edges
                    playPickupSound();
                }
                if (objType[i] == 2) {  //obstacle
                    fuel = fuel - 10;
                    insultIndex = rand() % 6;    // only a real hit starts an insult
                    insultTimer = 40;            // 40 frames = 4 seconds
                    flashCode = 12; flashTimer = 4;      // red flash on the road edges
                    blinkTimer = 10;                     // car blinks for about 1 second
                    playCrashSound();
                }

                objActive[i] = false;
            }
        }
    }
}


// ============================================================================
//  MENU  (Play / High scores / Credits / Quit)
// ============================================================================
int topScores[5] = { 0, 0, 0, 0, 0 };      // best 5 scores of this session, biggest first

const char scoreFile[] = "highscores.txt";   // saved next to the program (in its working folder)

void loadScores()                          // reads the 5 saved scores from the file (called once at start)
{
    ifstream in(scoreFile);
    if (!in) return;                       // no file yet (first run): the scores stay 0
    for (int i = 0; i < 5; i++)
        if (!(in >> topScores[i]))         // file damaged or too short: use 0 for the missing ones
            topScores[i] = 0;
    in.close();
    bestScore = topScores[0];              // the best score of all time is the top of the table
}

void saveScores()                          // writes the 5 scores to the file, one per line
{
    ofstream out(scoreFile);
    if (!out) return;                      // could not open the file: just skip saving
    for (int i = 0; i < 5; i++)
        out << topScores[i] << endl;
    out.close();
}

void recordScore(int sc)                   // puts a score into the table (insertion into a sorted array)
{
    if (sc <= 0) return;
    for (int i = 0; i < 5; i++)
    {
        if (sc > topScores[i])             // found the place where it belongs
        {
            for (int j = 4; j > i; j--)    // shift the lower scores down one place (the last one falls off)
                topScores[j] = topScores[j - 1];
            topScores[i] = sc;
            saveScores();                  // save to the file every time the table changes
            return;
        }
    }
}

// ---- menu colours ----
const COLORREF cPANEL = RGB(12, 10, 40);       // dark blue panel
const COLORREF cNEON = RGB(0, 255, 255);       // cyan border
const COLORREF cPINK = RGB(255, 60, 180);      // pink inner border
const COLORREF cSELECT = RGB(255, 210, 40);    // highlighted menu item

// ---- menu layout (filled in by layoutMenu) ----
int horizonY = 0;                              // where the sky meets the ground
int bandTop = 0;                               // top of the road strip at the bottom
int panelX = 0, panelY = 0, panelW = 0, panelH = 0;

void layoutMenu()
{
    horizonY = winH * 55 / 100;
    bandTop = winH - 180;                      // the road strip is 150 pixels tall
    panelW = 480;
    panelX = (winW - panelW) / 2;              // panel in the middle
    panelY = 30;
    panelH = bandTop - 20 - panelY;            // as tall as fits above the road, but not more than 420
    if (panelH > 420) panelH = 420;
}

int mix(int a, int b, int t, int tmax)         // a number t/tmax of the way from a to b
{
    return a + (b - a) * t / tmax;
}

COLORREF skyColour(int y)                      // deep indigo at the top -> hot pink at the horizon
{
    int yy = (y / 8) * 8;                      // the sky is drawn in 8-pixel bands
    if (yy > horizonY) yy = horizonY;
    return RGB(mix(20, 255, yy, horizonY), mix(10, 100, yy, horizonY), mix(70, 150, yy, horizonY));
}

// text with its own background colour, NOT padded (the panel behind it already has that colour)
void drawLabel(int x, int y, const char s[], COLORREF fg, COLORREF bg, int ht)
{
    char text[20];
    int n = 0;
    for (int i = 0; s[i] != '\0' && n < 19; i++)
        text[n++] = s[i];
    text[n] = '\0';
    myDrawText(x, y, ht, text, fg, bg);
}

void drawNumberLabel(int x, int y, const char label[], int num, COLORREF fg, COLORREF bg, int ht)
{
    char text[20];
    int n = 0;
    for (int i = 0; label[i] != '\0' && n < 19; i++)
        text[n++] = label[i];
    char digits[12];
    int d = 0;
    if (num <= 0) digits[d++] = '0';
    while (num > 0 && d < 11)
    {
        digits[d++] = (char)('0' + num % 10);
        num = num / 10;
    }
    while (d > 0 && n < 19)
        text[n++] = digits[--d];
    text[n] = '\0';
    myDrawText(x, y, ht, text, fg, bg);
}

int textWidthGuess(const char s[], int ht)     // rough width in pixels, used to centre text
{
    return (int)strlen(s) * ht * 6 / 10;
}

// ---- the fun background: sunset sky, stars, sun, city skyline, neon ground, road strip ----
// withStrip = false is used in-game (the road strip is only for the menu)
void drawMenuBackground(bool withStrip = true)
{
    // 1. sky in horizontal bands
    for (int y = 0; y < horizonY; y += 8)
    {
        COLORREF c = skyColour(y);
        myRect(0, y, winW, y + 8, c, c);
    }

    // 2. stars (a fixed "random" sequence so they are in the same places every time)
    unsigned int seed = 12345;
    for (int i = 0; i < 70; i++)
    {
        seed = seed * 1103515245u + 12345u;
        int sx = (int)((seed >> 8) % (unsigned int)winW);
        seed = seed * 1103515245u + 12345u;
        int sy = (int)((seed >> 8) % (unsigned int)(horizonY - 60));
        int size = (i % 5 == 0) ? 3 : 2;
        myRect(sx, sy, sx + size, sy + size, cWHITE, cWHITE);
    }

    // 3. sun: a round shape built from thin strips, yellow at the top -> pink at the bottom, with gaps
    int r = winH / 8;                                              // radius
    int sunX = winW / 6;
    int sunY = horizonY - r;                                       // centre: the skyline will hide the bottom edge
    for (int dy = -r; dy < r; dy += 4)
    {
        if (dy <= 0 && ((dy + r) / 4) % 3 != 2)     //retro gaps in the lower half
        {
            int half = (int)sqrt((double)(r * r - dy * dy));   //half the width of the circle at this height

            COLORREF c = RGB(255, mix(235, 90, dy + r, 2 * r),
                mix(80, 140, dy + r, 2 * r));

            myRect(sunX - half, sunY + dy, sunX + half, sunY + dy + 4, c, c);
        }
    }

    // 4. city skyline along the horizon, with some lit windows
    COLORREF building = RGB(30, 15, 60);
    COLORREF lit = RGB(255, 220, 90);
    unsigned int s2 = 777;
    int bx = 0;
    while (bx < winW)
    {
        s2 = s2 * 1103515245u + 12345u;
        int bw = 30 + (int)((s2 >> 8) % 40);                       // 30 to 69 wide
        s2 = s2 * 1103515245u + 12345u;
        int bh = 25 + (int)((s2 >> 8) % 90);                       // 25 to 114 tall
        myRect(bx, horizonY - bh, bx + bw, horizonY, building, building);
        for (int wy = horizonY - bh + 8; wy < horizonY - 8; wy += 14)
            for (int wx = bx + 6; wx < bx + bw - 8; wx += 12)
            {
                s2 = s2 * 1103515245u + 12345u;
                if ((s2 >> 12) % 3 == 0)                           // about 1 window in 3 is lit
                    myRect(wx, wy, wx + 4, wy + 6, lit, lit);
            }
        bx += bw;
    }

    // 5. ground with neon grid lines getting further apart (looks like it stretches toward you)
    COLORREF ground = RGB(25, 15, 45);
    COLORREF grid = RGB(120, 30, 160);
    myRect(0, horizonY, winW, winH, ground, ground);
    int gy = horizonY + 6;
    int gap = 6;
    int groundEnd = withStrip ? bandTop - 6 : winH;                // in-game the grid runs to the bottom
    while (gy < groundEnd)
    {
        myRect(0, gy, winW, gy + 2, grid, grid);
        gy += gap;
        gap += 4;
    }

    // 6. road strip with white edges and yellow dashes in the middle (menu only)
    if (withStrip)
    {
        COLORREF asphalt = colourOf(0);
        myRect(0, bandTop, winW, bandTop + 150, asphalt, asphalt);
        myRect(0, bandTop, winW, bandTop + 6, cWHITE, cWHITE);
        myRect(0, bandTop + 144, winW, bandTop + 150, cWHITE, cWHITE);
        for (int x = 0; x < winW; x += 70)
            myRect(x, bandTop + 72, x + 40, bandTop + 78, cYELLOW, cYELLOW);
    }
}

// ---- two cars cruising along the road strip (the moving part of the background) ----
const int CARPX = 6;                           // block size of the menu cars (the game uses 10)
int mCarX[2], mCarDir[2], mCarSpeed[2], mCarCode[2];     // x position, direction (+1/-1), pixels per frame, colour

void initMenuCars()
{
    mCarDir[0] = -1; mCarX[0] = winW - 200; mCarSpeed[0] = 14; mCarCode[0] = 20;    // top lane, drives left
    mCarDir[1] = 1;  mCarX[1] = 100;        mCarSpeed[1] = 9;  mCarCode[1] = 22;    // bottom lane, drives right
}

// the car sprite turned on its side: dir = 1 faces right, dir = -1 faces left
void drawSideCar(int x, int y, int dir, int bodyCode)
{
    for (int i = 0; i < spriteH; i++)
    {
        for (int j = 0; j < spriteW; j++)
        {
            int code = carSprite[i][j];

            if (code != 0)
            {
                if (code == 1)
                    code = bodyCode;

                int dx = (dir > 0) ? (spriteH - 1 - i) : i;     //sprite row 0 is the FRONT of the car

                COLORREF c = colourOf(code);

                myRect(x + dx * CARPX, y + j * CARPX,
                    x + (dx + 1) * CARPX, y + (j + 1) * CARPX, c, c);
            }
        }
    }
}

void animateMenuCars()                         // call once per frame
{
    COLORREF asphalt = colourOf(0);
    int len = spriteH * CARPX;                 // length of a sideways car (60 px)
    int wid = spriteW * CARPX;                 // width (48 px)
    for (int k = 0; k < 2; k++)
    {
        int y = bandTop + (k == 0 ? 15 : 87);  // centred in its lane
        int oldX = mCarX[k];
        mCarX[k] += mCarDir[k] * mCarSpeed[k];

        // rub out only the strip the car just left behind (this keeps it from flickering)
        if (mCarDir[k] > 0)
            myRect(oldX, y, oldX + mCarSpeed[k], y + wid, asphalt, asphalt);
        else
            myRect(oldX + len - mCarSpeed[k], y, oldX + len, y + wid, asphalt, asphalt);

        // gone off the screen: come back from the other side in a new colour
        if (mCarDir[k] > 0 && mCarX[k] > winW)
        {
            mCarX[k] = -len;
            mCarCode[k] = 20 + (mCarCode[k] - 20 + 1) % 4;
        }
        if (mCarDir[k] < 0 && mCarX[k] < -len)
        {
            mCarX[k] = winW;
            mCarCode[k] = 20 + (mCarCode[k] - 20 + 1) % 4;
        }
        drawSideCar(mCarX[k], y, mCarDir[k], mCarCode[k]);
    }
}

void drawPanel(const char title[], int ht)     // the dark neon panel with a title
{
    myRect(panelX, panelY, panelX + panelW, panelY + panelH, cNEON, cPANEL);
    myRect(panelX + 6, panelY + 6, panelX + panelW - 6, panelY + panelH - 6, cPINK, cPANEL);
    drawLabel(panelX + (panelW - textWidthGuess(title, ht)) / 2, panelY + 24, title, cSELECT, cPANEL, ht);
}

const int MENU_COUNT = 4;
char menuItems[MENU_COUNT][20] = { "PLAY GAME", "HIGH SCORES", "CREDITS", "QUIT" };

void drawMenuItems(int selected)               // the selected item gets a yellow bar behind it
{
    for (int i = 0; i < MENU_COUNT; i++)
    {
        int y = panelY + 110 + i * 56;
        COLORREF bg = (i == selected) ? cSELECT : cPANEL;
        COLORREF fg = (i == selected) ? cBLACK : cWHITE;
        myRect(panelX + 30, y, panelX + panelW - 30, y + 44, bg, bg);
        drawLabel(panelX + 60, y + 8, menuItems[i], fg, bg, 28);
    }
}

void showHighScores()
{
    drawPanel("HIGH SCORES", 36);
    for (int i = 0; i < 5; i++)
    {
        int y = panelY + 100 + i * 50;
        COLORREF col = (i == 0) ? cSELECT : cWHITE;                // the best one in gold
        char label[6] = { (char)('1' + i), '.', ' ', ' ', '\0', '\0' };
        if (topScores[i] > 0)
            drawNumberLabel(panelX + 110, y, label, topScores[i], col, cPANEL, 28);
        else
        {
            char none[12] = { label[0], '.', ' ', ' ', '-', '-', '-', '\0' };
            drawLabel(panelX + 110, y, none, cGREY, cPANEL, 28);
        }
    }
    drawLabel(panelX + 110, panelY + panelH - 40, "ENTER or ESC: back", cGREY, cPANEL, 16);

    int k = 0;
    while (k != ESCKEY && k != 13)
    {
        k = CheckKeyPressed(40);
        animateMenuCars();
    }
}


char creditName[3][20] = { "Meeraab", "Abbas", "Inshal" };
char creditRole[3][20] = { "Visuals & Menu", "World & Objects", "Rules & Sound" };

void showCredits()
{
    drawPanel("CREDITS", 36);
    for (int i = 0; i < 3; i++)
    {
        int y = panelY + 100 + i * 70;
        drawLabel(panelX + 80, y, creditName[i], cSELECT, cPANEL, 28);
        drawLabel(panelX + 80, y + 34, creditRole[i], cWHITE, cPANEL, 18);
    }
    drawLabel(panelX + 80, panelY + 100 + 3 * 70 + 6, "PF Group Project", cNEON, cPANEL, 18);
    drawLabel(panelX + 80, panelY + panelH - 40, "ENTER or ESC: back", cGREY, cPANEL, 16);

    int k = 0;
    while (k != ESCKEY && k != 13)
    {
        k = CheckKeyPressed(40);
        animateMenuCars();
    }
}

bool showMenu()                                // true = start a game, false = quit the program
{
    layoutMenu();
    drawMenuBackground();
    initMenuCars();

    int selected = 0;
    bool redraw = true;                        // does the panel need drawing?
    while (true)
    {
        if (redraw)
        {
            drawPanel("HIGHWAY RUSH", 44);
            drawMenuItems(selected);
            drawLabel(panelX + (panelW - textWidthGuess("UP/DOWN + ENTER", 16)) / 2, panelY + panelH - 40,
                "UP/DOWN + ENTER", cGREY, cPANEL, 16);
            redraw = false;
        }

        int key = CheckKeyPressed(40);         // doubles as the animation frame delay

        if (key == UPKEY || key == 'W')
        {
            selected = (selected + MENU_COUNT - 1) % MENU_COUNT;   // up (wraps from the top to the bottom)
            drawMenuItems(selected);
            playMenuMoveSound();
        }
        else if (key == DOWNKEY || key == 'S')
        {
            selected = (selected + 1) % MENU_COUNT;                // down (wraps around)
            drawMenuItems(selected);
            playMenuMoveSound();
        }
        else if (key == 13)                                        // ENTER
        {
            playMenuSelectSound();
            if (selected == 0) return true;                        // PLAY GAME
            if (selected == 3) return false;                       // QUIT
            if (selected == 1) showHighScores();
            else showCredits();
            redraw = true;                                         // coming back: draw the menu panel again
        }
        else if (key == ESCKEY)
            return false;

        animateMenuCars();
    }
}

int lastScore = -1, lastLevel = -1, lastFuel = -1, lastBest = -1;   // what the HUD currently shows

void drawHudPanel(int hudX)                        // neon panel behind score / level / fuel / insults
{
    int x1 = hudX - 20, y1 = roadTop - 10;
    int x2 = hudX + 320, y2 = roadTop + 350;
    myRect(x1, y1, x2, y2, cNEON, cPANEL);
    myRect(x1 + 6, y1 + 6, x2 - 6, y2 - 6, cPINK, cPANEL);
}

void playGame()                                    // one whole game (and its restarts); returns to the menu when done
{
    int hudX = roadLeft + roadW * block + 40;

    bool again = true;
    while (again)                                    // one pass = one whole game
    {
        // ---- reset everything for a fresh game ----
        fuel = 100;
        score = 0;
        objectSpeed = 3;
        insultTimer = 0;
        flashTimer = 0;
        blinkTimer = 0;
        carBody = 20;
        carLane = 1;
        carRow = roadH - 16;
        clearObjects();
        drawMenuBackground(false);                   // sunset sky, stars, skyline (no road strip)
        drawHudPanel(hudX);                          // neon HUD panel
        invalidateScreen();                          // redraw the whole road once
        lastScore = lastLevel = lastFuel = lastBest = -1;          // redraw all HUD numbers once

        int timerCount = 0;
        bool continueGame = true;

        char title[] = "HIGHWAY RUSH";
        myDrawText(hudX, roadTop, 24, title, cYELLOW, cPANEL);

        //Game start

        while (fuel > 0 && continueGame) {
            int key = CheckKeyPressed(100);

            if (key == ESCKEY)
                continueGame = false;
            else if (key == 'M')
                soundOn = !soundOn;
            else
                moveCar(key);

            generateMap();
            moveObjects();
            checkCollision();

            if (insultTimer > 0) {
                if (insultTimer == 40) {         // draw the insult once, on the frame of the hit (not every frame)
                    myRect(hudX, roadTop + 245, hudX + 300, roadTop + 335, cPANEL, cPANEL);   // wipe the whole insult area first
                    drawText(hudX, roadTop + 250, "OUCH!", cRED, 24, cPANEL);
                    drawText(hudX, roadTop + 282, insults[insultIndex][0], cRED, 16, cPANEL);
                    drawText(hudX, roadTop + 306, insults[insultIndex][1], cRED, 16, cPANEL);
                }
                insultTimer--;
                if (insultTimer == 0)        // time's up: wipe the whole area with a panel-coloured rectangle
                    myRect(hudX, roadTop + 245, hudX + 300, roadTop + 335, cPANEL, cPANEL);
            }


            //Fuel and Score
            timerCount++;
            if (timerCount % 5 == 0) {
                fuel -= 1;
                score += 5;

                if (score % 40 == 0 && objectSpeed < 10)
                {
                    objectSpeed++;
                    playLevelUpSound();
                }
            }

            if (fuel <= 0)
                fuel = 0;

            if (fuel > 0 && fuel <= 25 && timerCount % 20 == 0)
                playLowFuelSound();              // warning beep about every 2 seconds

            carBody = 20 + (score / 100) % 4;
            dashOffset += 2;                     // dashes scroll

            bool showCar = true;                 // blink: car hidden on odd frames after a hit
            if (blinkTimer > 0) { showCar = (blinkTimer % 2 == 0); blinkTimer--; }

            buildRoad();                         // 1. empty road into the grid
            if (flashTimer > 0) flashTimer--;    //    (road-edge flash counts down)
            stampObjects();                      // 2. objects on top
            if (showCar)
                stampSprite(carSprite, carLane, carRow, carBody);   // 3. car on top
            renderRoad();                        // 4. only changed blocks go to the screen

            // HUD: redraw a value only when it changed (redrawing every frame is what made it blink)
            if (score != lastScore)
            {
                drawNumber(hudX, roadTop + 30, "SCORE: ", score, cWHITE, cPANEL); lastScore = score;
            }
            if (objectSpeed - 2 != lastLevel)
            {
                drawNumber(hudX, roadTop + 60, "LEVEL: ", objectSpeed - 2, cGREY, cPANEL); lastLevel = objectSpeed - 2;
            }
            if (bestScore != lastBest)
            {
                drawNumber(hudX, roadTop + 130, "BEST: ", bestScore, cYELLOW, cPANEL); lastBest = bestScore;
            }
            if (fuel != lastFuel)
            {
                drawFuelBar(hudX, roadTop + 90, fuel); lastFuel = fuel;
            }



        }

        if (!continueGame) return;                       // ESC during the game: straight back to the menu

        //KHEL KHATAM
        bool newBest = (score > bestScore);
        if (newBest) bestScore = score;
        recordScore(score);                              // into the high score table

        int cx = roadLeft + 60;                          // left edge of the panel text
        int cy = roadTop + (roadH * block) / 2 - 90;     // a bit above the middle of the road
        myRect(roadLeft + 20, cy - 20, roadLeft + roadW * block - 20, cy + 190, cRED, cBLACK);   // red border, black inside
        drawText(cx, cy, "KHEL KHATAM", cRED, 40);
        drawNumber(cx, cy + 60, "SCORE: ", score, cWHITE);
        drawNumber(cx, cy + 90, "BEST: ", bestScore, cYELLOW);
        if (newBest && fuel <= 0)
            drawText(cx, cy + 120, "NEW BEST SCORE!", cGREEN, 20);
        drawText(cx, cy + 148, "ENTER = play again", cGREY, 16);
        drawText(cx, cy + 168, "ESC = quit", cGREY, 16);

        if (fuel <= 0)                                   // fuel ran out (not ESC)
        {
            if (newBest) playWinSound();
            else playLoseSound();
        }

        int k = 0;
        while (k != ESCKEY && k != 13)                   // wait for ESC or ENTER (13 = ENTER)
            k = CheckKeyPressed(100);
        again = (k == 13);                               // ENTER = play another game

    }

}

int main() {



    // Make Windows scaling aware, maximize the console, and set its title.
    SetProcessDPIAware();   //tells window that we got the scaling you dont have to adjust it. We have the scaling according to our coordinates
    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);   //maximizes the window when game starts
    SetConsoleTitleA("Highway Rush");  //optional: changes the title the console shows when started

    CONSOLE_CURSOR_INFO cursor;                       // hide the blinking text cursor
    cursor.dwSize = 1;
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);

    // Wait briefly for the maximized console dimensions to settle.
    RECT area;
    int lastW = -1, lastH = -1, stable = 0;
    for (int i = 0; i < 40 && stable < 4; i++)
    {
        Sleep(100);
        GetClientRect(GetConsoleWindow(), &area);
        if (area.right == lastW && area.bottom == lastH) stable++;
        else stable = 0;
        lastW = area.right;
        lastH = area.bottom;
    }
    winW = area.right;                                // remember the window size for everyone
    winH = area.bottom;
    ClearScreen();
    myRect(0, 0, winW, winH, cBLACK, cBLACK);

    // Calculate and clamp the road dimensions, then centre the road.
    roadH = (winH - 40) / block;
    if (roadH > 120) roadH = 120;
    if (roadH < 40)  roadH = 40;
    roadLeft = (winW - roadW * block) / 2;
    roadTop = (winH - roadH * block) / 2;

    srand(time(0));          //initialization (random number generator) as the program uses the concept of random lanes etc.s
    loadScores();                                     // bring back the saved high scores

    while (showMenu())                                // menu first; PLAY GAME starts a game, then back to the menu
        playGame();

    return 0;
}