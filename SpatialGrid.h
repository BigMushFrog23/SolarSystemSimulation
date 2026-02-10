#pragma once
#include <vector>

// Forward declaration: tells the grid "Planet is a class, don't worry about the details yet"
class Planet; 

class SpatialGrid {
private:
    int m_cellSize;
    int m_cols, m_rows;
    std::vector<std::vector<Planet*>> m_cells;

public:
    SpatialGrid(int width, int height, int cellSize);

    void clear();
    void addPlanet(Planet* planet);
    
    // Returns a list of potential candidates for collision
    std::vector<Planet*> getNearby(Planet* planet);
};