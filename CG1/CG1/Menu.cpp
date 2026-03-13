#include "Menu.h"

Menu::Menu(sf::Font& font) : font(font) {}

void Menu::addButton(const std::string& text, std::function<void()> action, float posX, float posY) {
    MenuButton button;
    button.shape.setSize(sf::Vector2f(200, 50));
    button.shape.setPosition(posX, posY);
    button.shape.setFillColor(sf::Color::Blue);
    button.text.setFont(font);
    button.text.setString(text);
    button.text.setCharacterSize(20);
    button.text.setFillColor(sf::Color::White);
    button.text.setPosition(posX + 10, posY + 10);
    button.action = action;
    buttons.push_back(button);
}

void Menu::addButton(const std::string& text, std::function<void()> action, float posX, float posY, sf::Color color) {
    MenuButton button;
    button.shape.setSize(sf::Vector2f(200, 50));
    button.shape.setPosition(posX, posY);
    button.shape.setFillColor(sf::Color::Blue);
    button.shape.setOutlineColor(color);
    button.shape.setOutlineThickness(-3);
    button.text.setFont(font);
    button.text.setString(text);
    button.text.setCharacterSize(20);
    button.text.setFillColor(sf::Color::White);
    button.text.setPosition(posX + 10, posY + 10);
    button.action = action;
    buttons.push_back(button);
}

void Menu::changeColor(sf::Color color) {
    buttons[buttons.size() - 2].shape.setOutlineColor(color);
}

void Menu::draw(sf::RenderWindow& window) {
    for (const auto& button : buttons) {
        window.draw(button.shape);
        window.draw(button.text);
    }
}

void Menu::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed) {
        for (auto& button : buttons) {
            if (button.shape.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                button.action();
            }
        }
    }
}
