#include "Planet.h"
#include <cmath>

// We define the functions and constructor.
Planet::Planet(std::string name, float radius, float speed, sf::Vector2f pos)
    : m_name(name), m_speed(speed), m_direction(1.f, 1.f) {
    m_shape.setRadius(radius);
    m_shape.setPosition(pos);
    m_shape.setFillColor(sf::Color::Cyan);
}

void Planet::update(float deltaTime, int winX, int winY) {
    sf::Vector2f pos = m_shape.getPosition();
    float r = m_shape.getRadius();
    float diameter = r * 2.0f;

    // Bounce logic
    if (pos.x + diameter >= winX || pos.x <= 0) m_direction.x *= -1;
    if (pos.y + diameter >= winY || pos.y <= 0) m_direction.y *= -1;

    // Movement
    float length = std::sqrt(m_direction.x * m_direction.x + m_direction.y * m_direction.y);
    if (length != 0) {
        sf::Vector2f normalizedDir = m_direction / length;
        m_shape.move(normalizedDir * m_speed * deltaTime);
    }
}

void Planet::draw(sf::RenderWindow& window) {
    window.draw(m_shape);
}

sf::Vector2f Planet::getPosition() const {
    return m_shape.getPosition();
}

sf::Vector2f Planet::getCenter() const {
    float r = m_shape.getRadius();
    sf::Vector2f pos = m_shape.getPosition();

    // To get the center, I do Left + Radius, and Top + Radius, giving me half of the circle in x, and y, aka the center.
    // If needed, I can change the origin with m_shape.setOrigin({radius, radius}); for it to get me the center.
    return { pos.x + r, pos.y + r };
}

float Planet::getRadius() const {
    return m_shape.getRadius();
}