#include <SFML/Graphics.hpp>

int main()
{
    // VideoMode now uses sf::Vector2u for resolution in 3.0
    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "Test");

    while (window.isOpen())
    {
        // pollEvent now returns an optional/variant-like object
        while (const std::optional event = window.pollEvent())
        {
            // Check if the event is the 'Closed' type
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear();
        // Draw things here
        window.display();
    }

    return 0;
}