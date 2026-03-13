#ifndef MENU_YURA_H
#define MENU_YURA_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <thread>
#include <functional>

struct MenuButton {
    sf::RectangleShape shape;
    sf::Text text;
    std::function<void()> action;
};

class Menu {
private:
    sf::Font& font;
    std::vector<MenuButton> buttons;
public:
    Menu(sf::Font& font);
    void addButton(const std::string& text, std::function<void()> action, float posX, float posY);
    void addButton(const std::string& text, std::function<void()> action, float posX, float posY, sf::Color color);
    void draw(sf::RenderWindow& window);
    void handleEvent(sf::Event& event);
    void changeColor(sf::Color color);
};


struct ImageWindowVariables {
    bool colors_displayed = 0;
    bool displayed = 0;
    int selection = 0;
    sf::IntRect selectedRect;
    sf::Texture texture;
};

#endif