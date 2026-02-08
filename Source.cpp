#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <typeinfo>

class Planet {
    std::string m_name;
    sf::CircleShape m_shape; // Renamed for clarity
    float m_speed;
    sf::Vector2f m_direction;

public:
    // Constructor for basic position and initialize direction
    Planet(std::string name, float radius, float speed, sf::Vector2f pos)
        : m_name(name), m_speed(speed), m_direction(1.f, 1.f)
    {
        m_shape.setRadius(radius);
        m_shape.setPosition(pos);
        m_shape.setFillColor(sf::Color::Cyan);
    }

    void update(float deltaTime, int winX, int winY) {
        sf::Vector2f pos = m_shape.getPosition();
        float r = m_shape.getRadius();
        sf::FloatRect boundingBox = m_shape.getGlobalBounds();

        float nextPositionX = pos.x + (r * 2);
        float nextPositionY = pos.y + (r * 2);

        // Bounce logic for each object

        // We check the next position, and if our radius touches something with the type Planet, then we bounce.
        // If we touch nothing, its fine.

        if (nextPositionX)


        if (nextPositionX >= winX || pos.x <= 0) m_direction.x *= -1;
        if (nextPositionY >= winY || pos.y <= 0) m_direction.y *= -1;

        // Movement for each object
        float length = std::sqrt(m_direction.x * m_direction.x + m_direction.y * m_direction.y);
        sf::Vector2f normalizedDir = m_direction / length;

        m_shape.move(normalizedDir * m_speed * deltaTime);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(m_shape);
    }
};

int main()
{
    // sf::VideoMode({size_x, size_y}) | opens a window.
    // , "Title, | is the title.
    // , sf::Style::Resize. | optional, it's the style of window.
    // , sf::State::Windowed | optional, can set it to "Windowed" or "Fullscreen".

    // Use sf::RenderWindow if using Graphics.hpp
    // otherwise just sf::Window
    int windowSizeX = 800;
    int windowSizeY = 800;

    sf::RenderWindow window(sf::VideoMode({ (unsigned int)windowSizeX, (unsigned int)windowSizeY }), "Title", sf::State::Windowed);

    // window.setVerticalSyncEnabled(true); // call it once after creating the window, if the need to sync the framerate to the monitor is needed.
    // window.setFramerateLimit(144); // call it once after creating the window, if a specific framerate is needed
    // Never use both at the same time.


    // Initialization: Anything that should "persist" (scores, player positions, textures) must be declared before the main loop.

    

    // Delta time, the time since the last frame, to keep things at a consistent speed no matter the frame rate.
    sf::Clock clock;

    // Create Planets

    std::vector<Planet> Planets;

    Planets.push_back(Planet("Earth", 50.f, 400.f,{ 200.f, 240.f }));
    Planets.push_back(Planet("Mars", 30.f, 250.f, { 350.f, 600.f }));

    // Main loop
    while (window.isOpen())
    {
        // restart() returns the time elapsed since the last restart and then resets to zero.
        float deltaTime = clock.restart().asSeconds();
        if (deltaTime > 0.1f) deltaTime = 0.1f; // To not let deltaTime get too high, and make the player teleport

        // Printing FPS to console
        std::cout << 1.0f / deltaTime << " FPS" << std::endl;

        // Check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {

            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
            {
                // We close after requesting the close, so if needed, we can save the game or such before doing window.close();
                window.close();
            }
        }

        for (auto& planet : Planets)
        {
            planet.update(deltaTime, windowSizeX, windowSizeY);
        }

        // clear the window with black color
        window.clear(sf::Color::Black);

        // draw everything here v

        for (auto& planet : Planets)
        {
            planet.draw(window);
        }

        // draw everything here ^

        // end the current frame
        window.display();

    }

    return 0;
}