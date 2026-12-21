#include "Geometry.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

constexpr int white = 255, gray = 150, black = 0;

Grid makeGrid() {
    return Grid(height, string(width, emptyPixel));
}

bool inGrid(Point point) {
    return point.x >= 0 && point.x < width && point.y >= 0 && point.y < height;
}

string readLine(string prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) exit(0);
    return line;
}

Point readPoint(string prompt) {
    while (true) {
        istringstream input(readLine(prompt));
        Point point;
        char extra;
        if (input >> point.x >> point.y && !(input >> extra) && inGrid(point))
            return point;
        cout << "Enter two integers separated by a space. X ranges from 0 to " << width - 1
             << ", Y ranges from 0 to " << height - 1 << ".\n";
    }
}

void printGrid(const Grid& grid) {
    for (int row = height - 1; row >= 0; --row) {
        if (row < 10) cout << ' ';
        cout << row << " " << grid[row] << '\n';
    }
    cout << "   ";
    for (int column = 0; column < width; ++column) cout << column % 10;
    cout << '\n';
}

void saveGrid(const Grid& grid, string name) {
    ofstream file(name);
    file << "P2\n" << width << ' ' << height << '\n' << white << '\n';
    for (int row = height - 1; row >= 0; --row) {
        for (char pixel : grid[row]) {
            int color = white;
            if (pixel == border) color = black;
            if (pixel == paint) color = gray;
            file << color << ' ';
        }
        file << '\n';
    }
    file.close();
    if (file) cout << "Saved to " << name << '\n';
    else cout << "Could not write to " << name << '\n';
}

int countDifferences(const Grid& first, const Grid& second) {
    int differences = 0;
    for (int row = 0; row < height; ++row)
        for (int column = 0; column < width; ++column)
            if (first[row][column] != second[row][column]) ++differences;
    return differences;
}

int drawLine(Grid& grid, Point start, Point end) {
    int deltaX = abs(end.x - start.x);
    int deltaY = abs(end.y - start.y);
    int stepX = end.x > start.x ? 1 : -1;
    int stepY = end.y > start.y ? 1 : -1;
    int major = max(deltaX, deltaY);
    int minor = min(deltaX, deltaY);
    int decision = 2 * minor - major;
    Point current = start;
    grid[current.y][current.x] = border;

    for (int step = 0; step < major; ++step) {
        if (deltaX >= deltaY) current.x += stepX;
        else current.y += stepY;

        if (decision >= 0) {
            if (deltaX >= deltaY) current.y += stepY;
            else current.x += stepX;
            decision -= 2 * major;
        }
        decision += 2 * minor;
        grid[current.y][current.x] = border;
    }
    return major;
}

void drawDDA(Grid& grid, Point start, Point end) {
    int deltaX = end.x - start.x;
    int deltaY = end.y - start.y;
    int steps = max(abs(deltaX), abs(deltaY));
    grid[start.y][start.x] = border;
    for (int step = 1; step <= steps; ++step) {
        int x = lround(start.x + double(step * deltaX) / steps);
        int y = lround(start.y + double(step * deltaY) / steps);
        grid[y][x] = border;
    }
}

void drawContour(Grid& grid, const Polygon& vertices) {
    for (size_t index = 0; index < vertices.size(); ++index)
        drawLine(grid, vertices[index], vertices[(index + 1) % vertices.size()]);
}

int scanlineFill(Grid& grid, const Polygon& vertices) {
    int filled = 0;
    for (int row = 0; row < height; ++row) {
        vector<double> crossings;
        for (size_t index = 0; index < vertices.size(); ++index) {
            Point start = vertices[index];
            Point end = vertices[(index + 1) % vertices.size()];
            if (start.y > end.y) swap(start, end);
            if (row < start.y || row >= end.y) continue;
            double offset = double((row - start.y) * (end.x - start.x)) / (end.y - start.y);
            crossings.push_back(start.x + offset);
        }
        sort(crossings.begin(), crossings.end());
        for (size_t pairIndex = 0; pairIndex + 1 < crossings.size(); pairIndex += 2) {
            int left = floor(crossings[pairIndex]) + 1;
            for (int column = left; column < crossings[pairIndex + 1]; ++column) {
                if (grid[row][column] != emptyPixel) continue;
                grid[row][column] = paint;
                ++filled;
            }
        }
    }
    return filled;
}

int floodFill(Grid& grid, Point seed, int connectivity, size_t& peak) {
    const Point directions[eight] = {
        {1,0}, {-1,0}, {0,1}, {0,-1}, {1,1}, {1,-1}, {-1,1}, {-1,-1}
    };
    peak = 0;
    if (!inGrid(seed) || grid[seed.y][seed.x] != emptyPixel) return 0;
    stack<Point> pending;
    pending.push(seed);
    grid[seed.y][seed.x] = paint;
    peak = 1;
    int filled = 0;
    while (!pending.empty()) {
        Point current = pending.top();
        pending.pop();
        ++filled;
        for (int index = 0; index < connectivity; ++index) {
            Point next = {current.x + directions[index].x, current.y + directions[index].y};
            if (!inGrid(next) || grid[next.y][next.x] != emptyPixel) continue;
            grid[next.y][next.x] = paint;
            pending.push(next);
            peak = max(peak, pending.size());
        }
    }
    return filled;
}

