#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Planet.h"
#include "SpatialGrid.h"

int main() {
    // Window settings
    int windowSizeX = 800;
    int windowSizeY = 800;
    int cellSize = 100; // Each cell is 100x100 pixels

    sf::RenderWindow window(sf::VideoMode({ (unsigned int)windowSizeX, (unsigned int)windowSizeY }), "Planet Simulation");
    sf::Clock clock;

    // Initializing Grid with window size
    SpatialGrid grid(windowSizeX, windowSizeY, cellSize);

    // Create Planets
    std::vector<Planet> planets;
    planets.push_back(Planet("Earth", 50.f, 400.f, { 200.f, 240.f }));
    planets.push_back(Planet("Mars", 30.f, 250.f, { 350.f, 600.f }));
    planets.push_back(Planet("Jupiter", 60.f, 150.f, { 500.f, 100.f }));

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        if (deltaTime > 0.1f) deltaTime = 0.1f;

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Grid & Physics

        // First we clear the grid from the previous frame's positions
        grid.clear();

        // Here we will Update positions and then add planets to their new grid cells
        for (auto& planet : planets) {
            planet.update(deltaTime, windowSizeX, windowSizeY);
            grid.addPlanet(&planet); // Pass the address of the planet
        }

        // Check if any planets are near each other
        for (auto& planet : planets) {
            std::vector<Planet*> nearby = grid.getNearby(&planet);

            for (Planet* other : nearby) {
                // TO-DO What happens when they are in the same cell / adjacent
                // Check if the distance between their centers are <= the length of their radiuses combined, if so, they are colliding.
                // Else, nothing.
                std::cout << "Planet2: " << other << std::endl;
            }
        }

        // Rendering
        window.clear(sf::Color::Black);
        for (auto& planet : planets) {
            planet.draw(window);
        }
        window.display();
    }

    return 0;
}