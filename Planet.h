#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Planet {
private:
    std::string m_name;
    sf::CircleShape m_shape;
    float m_speed;
    sf::Vector2f m_direction;

public:
    Planet(std::string name, float radius, float speed, sf::Vector2f pos);

    void update(float deltaTime, int winX, int winY);
    void draw(sf::RenderWindow& window);

    // Getters
    sf::Vector2f getPosition() const;
    sf::Vector2f getCenter() const;
    float getRadius() const;
};