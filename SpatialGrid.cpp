#include "SpatialGrid.h"
#include "Planet.h" // Now we need the full Planet details to use getPosition()
#include <algorithm>  // For std::max/std::min to keep planets in bounds

SpatialGrid::SpatialGrid(int width, int height, int cellSize)
    : m_cellSize(cellSize) {
    m_cols = width / cellSize;
    m_rows = height / cellSize;
    m_cells.resize(m_cols * m_rows);
}

void SpatialGrid::clear() {
    for (auto& cell : m_cells) cell.clear();
}

void SpatialGrid::addPlanet(Planet* planet) {
    sf::Vector2f pos = planet->getPosition();

    // Convert pixel coordinates to grid coordinates
    // We use static_cast to safely convert to int. Instead of (int)value.
    int cellX = static_cast<int>(pos.x / m_cellSize);
    int cellY = static_cast<int>(pos.y / m_cellSize);

    // Clamp values so a planet slightly off-screen doesn't crash the game
    cellX = std::max(0, std::min(cellX, m_cols - 1));
    cellY = std::max(0, std::min(cellY, m_rows - 1));

    int index = cellX + (cellY * m_cols);
    m_cells[index].push_back(planet);
}

std::vector<Planet*> SpatialGrid::getNearby(Planet* planet) {
    std::vector<Planet*> nearby;
    sf::Vector2f pos = planet->getPosition();

    int cellX = static_cast<int>(pos.x / m_cellSize);
    int cellY = static_cast<int>(pos.y / m_cellSize);

    // Check the cell the planet is in, plus all 8 neighbors
    // This will do bottom left -> top left, bottom middle -> top middle, bottom right -> top right.
    for (int x = cellX - 1; x <= cellX + 1; ++x) {
        for (int y = cellY - 1; y <= cellY + 1; ++y) {
            // Make sure the neighbor cell is actually inside the screen.
            if (x >= 0 && x < m_cols && y >= 0 && y < m_rows) {
                int index = x + (y * m_cols);
                for (Planet* p : m_cells[index]) {
                    // Make sure we are not returning our own planet.
                    if (p != planet) {
                        nearby.push_back(p);
                    }
                }
            }
        }
    }
    return nearby;
}