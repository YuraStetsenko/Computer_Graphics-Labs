#ifndef CLICKBUTTON_YURA_H
#define CLICKBUTTON_YURA_H


#include <SFML/Graphics.hpp>
#include "RoundedRect.h"

class ClickButton : public sf::Drawable {
private:
    sf::ConvexShape button;
    sf::Text buttonText;

public:
    ClickButton(sf::Vector2f position, sf::Vector2f size, std::string text, sf::Font& font) {
        // Налаштування прямокутника кнопки
        CreateRoundedRectangle(button, position, size, 0.2, 20);
        button.setPosition(position);
        button.setFillColor(sf::Color::White);
        button.setOutlineColor(sf::Color::Black);
        button.setOutlineThickness(-2);

        // Налаштування тексту на кнопці
        buttonText.setFont(font);
        buttonText.setString(text);
        buttonText.setCharacterSize(size.y - 4);
        buttonText.setFillColor(sf::Color::Black);

        // Центрування тексту в кнопці
        sf::FloatRect textBounds = buttonText.getGlobalBounds();
        buttonText.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
        buttonText.setPosition(position.x + size.x / 2.0f, position.y + size.y / 2.0f);
        buttonText.setScale(0.9f, 0.9f);
    }

    bool process(sf::Vector2f mousePos) {
        if (button.getGlobalBounds().contains(mousePos))
            return true;

        return false;
    }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
        target.draw(button, states);
        target.draw(buttonText, states);
    }

    void setOrigin(sf::Vector2f origin) {
        button.setOrigin(origin);
    }

    void setScale(float factor_x, float factor_y) {
        button.setScale(factor_x, factor_y);
        buttonText.setScale(factor_x, factor_y);
    }

    void move(sf::Vector2f offset) {
        button.move(offset);
        buttonText.move(offset);
    }

    sf::FloatRect getGlobalBounds() {
        return button.getGlobalBounds();
    }

};

#endif