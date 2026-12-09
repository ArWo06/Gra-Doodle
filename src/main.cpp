#include <SFML/Graphics.hpp>
#include <optional>
#include<cmath>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({480, 720}), "Doodle");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear(sf::Color::White);
        window.display();
    }
}