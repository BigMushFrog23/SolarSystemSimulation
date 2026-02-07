#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    // sf::VideoMode({size_x, size_y}) | opens a window.
    // , "Title, | is the title.
    // , sf::Style::Resize. | optional, it's the style of window.
    // , sf::State::Windowed | optional, can set it to "Windowed" or "Fullscreen".

    // Use sf::RenderWindow if using Graphics.hpp
    // otherwise just sf::Window

    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "Title", sf::State::Windowed);

    // window.setVerticalSyncEnabled(true); // call it once after creating the window, if the need to sync the framerate to the monitor is needed.
    // window.setFramerateLimit(144); // call it once after creating the window, if a specific framerate is needed
    // Never use both at the same time.


    // Initialization: Anything that should "persist" (scores, player positions, textures) must be declared before the main loop.

    

    // Delta time, the time since the last frame, to keep things at a consistent speed no matter the frame rate.
    sf::Clock clock;

    // your speed should be in "pixels per second".
    float speed = 400.f;

    // Create shapes

    sf::CircleShape circle1(50.f);
    circle1.setFillColor(sf::Color(150, 20, 250));
    circle1.setPosition({ 400, 400 });

    // Main loop
    while (window.isOpen())
    {
        // restart() returns the time elapsed since the last restart and then resets to zero.
        float deltaTime = clock.restart().asSeconds();
        if (deltaTime > 0.1f) deltaTime = 0.1f; // To not let deltaTime get too high, and make the player teleport

        // Printing FPS to console
        std::cout << 1.0f / deltaTime << " FPS" << std::endl;

        // Get shape positions
        sf::Vector2f position = circle1.getPosition();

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

        // We get direction ready, to do direction -> magnitude -> normalize.
        sf::Vector2f direction(0.f, 0.f);

        sf::Vector2f pos = circle1.getPosition();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) direction.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) direction.y += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) direction.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) direction.x += 1.f;

        // We normalize the vector to get a consistent vector distance of 1, instead of ~1.41 when going diagonal.
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (length != 0)
        {
            direction /= length;
        }

        sf::Vector2f velocity = direction * speed;
        circle1.move(velocity * deltaTime);

        // clear the window with black color
        window.clear(sf::Color::Black);

        // draw everything here...
        // window.draw(...);

        window.draw(circle1);

        // end the current frame
        window.display();

    }

    return 0;
}