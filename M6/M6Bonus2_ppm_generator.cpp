// CSC 134
// M6BONUS2_ppm_generator
// CorreaTJ
// 11/29/26

#include <array>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

const int WIDTH = 320;
const int HEIGHT = 320;
const int CELL_SIZE = 20;

const array<string, 16> design = {
    "....GG......GG..",
    "...GGGRR..RRGGG.",
    ".GRRRR.PP.RRRRG.",
    ".RRRR.PPPP.RRRRR",
    "RRRR.PPPPPPRRRRR",
    ".RRR.PPPPPP.RRR.",
    "..SS.PPPPP.SSS..",
    "..S...PPPP...S..",
    "..K...YYYY...L..",
    "..KK..OOO..LLL..",
    "...K..OOO..L.L..",
    "...K..SSS..LLL..",
    "..HHH.SSSSSS....",
    ".HHHHHSSSSSS....",
    "HHHH..SSSSSS....",
    "..DD..SSSS..DD.."
};

void pixelColor(int x, int y, int &r, int &g, int &b);

int main() {
    ofstream outFile("output.ppm");
    if (!outFile) {
        cout << "Error: could not create output.ppm" << endl;
        return 1;
    }

    outFile << "P3\n";
    outFile << WIDTH << " " << HEIGHT << "\n";
    outFile << "255\n";

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int r = 0;
            int g = 0;
            int b = 0;
            pixelColor(x, y, r, g, b);
            outFile << r << " " << g << " " << b << "  ";
        }
        outFile << "\n";
    }

    outFile.close();
    cout << "Image created: output.ppm" << endl;
    return 0;
}

void pixelColor(int x, int y, int &r, int &g, int &b) {
    int row = y / CELL_SIZE;
    int col = x / CELL_SIZE;
    char pixel = design[row][col];

    // Default background: deep black.
    r = 8;
    g = 7;
    b = 13;

    if (pixel == 'G') {          // Tropical green leaves
        r = 76; g = 155; b = 34;
    } else if (pixel == 'R') {   // Red flowers and accents
        r = 220; g = 24; b = 43;
    } else if (pixel == 'P') {   // Purple twilight sky
        r = 111; g = 24; b = 111;
    } else if (pixel == 'S') {   // Stone pathway
        r = 91; g = 76; b = 83;
    } else if (pixel == 'K') {   // Golden key
        r = 255; g = 184; b = 35;
    } else if (pixel == 'Y') {   // Golden sunset
        r = 255; g = 211; b = 55;
    } else if (pixel == 'O') {   // Orange glow
        r = 255; g = 105; b = 24;
    } else if (pixel == 'L') {   // Lantern glow
        r = 255; g = 193; b = 55;
    } else if (pixel == 'H') {   // Straw hat
        r = 190; g = 128; b = 70;
    } else if (pixel == 'D') {   // Dice
        r = 239; g = 224; b = 202;
    }
}
