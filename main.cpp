#include "Geometry.h"
#include <cmath>
#include <iostream>
#include <sstream>

using namespace std;

constexpr int triangleSize = 3;
constexpr int quit = 0, segment = 1, triangle = 2, squareDemo = 3, stairsDemo = 4;

int main() {
    cout << "The origin is at the bottom left. X ranges from 0 to " << width - 1
         << ", Y ranges from 0 to " << height - 1 << ".\n"
         << emptyPixel << " background, " << border << " outline, " << paint << " fill.\n";
    while (true) {
        cout << "\n1. Line segment (Bresenham and DDA)\n2. Triangle\n3. Square\n"
                "4. Diagonal staircase\n0. Exit\n";
        istringstream input(readLine("Choice: "));
        int mode;
        char extra;
        if (!(input >> mode) || input >> extra || mode < quit || mode > stairsDemo) {
            cout << "Invalid menu choice.\n";
            continue;
        }
        if (mode == quit) return 0;
        if (mode == segment) {
            Point start = readPoint("Start point (x y): ");
            Point end = readPoint("End point (x y): ");
            Grid line = makeGrid(), dda = makeGrid();
            int steps = drawLine(line, start, end);
            drawDDA(dda, start, end);
            cout << "Bresenham\n";
            printGrid(line);
            cout << "DDA\n";
            printGrid(dda);
            cout << "Steps per algorithm: " << steps << ", pixels: " << steps + 1
                 << ", Euclidean length: " << hypot(end.x - start.x, end.y - start.y)
                 << "\nCells that differ: " << countDifferences(line, dda) << '\n';
            if (line != dda)
                cout << "At a midpoint, DDA rounds up. "
                        "Bresenham steps toward the endpoint along the minor axis.\n";
            saveGrid(line, "line.pgm");
            saveGrid(dda, "dda.pgm");
            continue;
        }

        Polygon vertices;
        Point seed{};
        if (mode == triangle) {
            for (int index = 0; index < triangleSize; ++index)
                vertices.push_back(readPoint("Vertex " + to_string(index + 1) + " (x y): "));
        } else if (mode == squareDemo) {
            vertices = {{2,2}, {6,2}, {6,6}, {2,6}};
            seed = {4,4};
        } else {
            vertices = {{10,2}, {16,8}, {10,14}, {4,8}};
            seed = {10,8};
        }

        Grid contour = makeGrid();
        drawContour(contour, vertices);
        cout << "Outline\n";
        printGrid(contour);
        Grid scan = contour;
        int inside = scanlineFill(scan, vertices);
        if (inside == 0) {
            cout << "No empty pixels inside the triangle. Choose different vertices.\n";
            continue;
        }
        if (mode == triangle) {
            do {
                seed = readPoint("Seed point inside the triangle (x y): ");
                if (scan[seed.y][seed.x] != paint) cout << "The point is on the outline or outside the triangle. Try again.\n";
            } while (scan[seed.y][seed.x] != paint);
        }
        cout << "Scanline fill: " << inside << " pixels\n";
        printGrid(scan);
        saveGrid(scan, "scan.pgm");
        cout << "Seed point (" << seed.x << ", " << seed.y << ")\n";
        for (int connectivity : {four, eight}) {
            Grid flood = contour;
            size_t peak;
            int filled = floodFill(flood, seed, connectivity, peak);
            cout << connectivity << "-connected flood fill: " << filled
                 << " pixels, peak stack size: " << peak << '\n';
            printGrid(flood);
            int outside = 0;
            for (int row = 0; row < height; ++row)
                for (int column = 0; column < width; ++column)
                    if (flood[row][column] == paint && scan[row][column] == emptyPixel)
                        ++outside;
            cout << "Cells that differ from scanline fill: " << countDifferences(scan, flood)
                 << ", pixels filled outside: " << outside
                 << ", pixels missed inside: " << inside - (filled - outside) << '\n';
            saveGrid(flood, "flood" + to_string(connectivity) + ".pgm");
        }
    }
}
