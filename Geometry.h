#pragma once

#include <cstddef>
#include <string>
#include <vector>

constexpr int width = 40, height = 20;
constexpr char emptyPixel = '.', border = '#', paint = '*';
constexpr int four = 4, eight = 8;

struct Point {
    int x, y;
};

using Grid = std::vector<std::string>;
using Polygon = std::vector<Point>;

Grid makeGrid();
bool inGrid(Point point);
std::string readLine(std::string prompt);
Point readPoint(std::string prompt);
void printGrid(const Grid& grid);
void saveGrid(const Grid& grid, std::string name);
int countDifferences(const Grid& first, const Grid& second);
int drawLine(Grid& grid, Point start, Point end);
void drawDDA(Grid& grid, Point start, Point end);
void drawContour(Grid& grid, const Polygon& vertices);
int scanlineFill(Grid& grid, const Polygon& vertices);
int floodFill(Grid& grid, Point seed, int connectivity, std::size_t& peak);
