#ifndef COLORMENU_YURA_H
#define COLORMENU_YURA_H

#include <SFML/Graphics.hpp>
#include "GradientRect.h"
#include "ClickButton.h"
#include "RoundedRect.h"

class ColorMenu {
private:
    sf::Font& font;
    sf::RenderWindow& window;
    sf::ConvexShape rect;
    GradientRect grad;
    ClickButton ok;
    sf::Vector2f mouseDiff;
    bool active = 0;
    bool moving = 0;

public:
    ColorMenu(sf::RenderWindow& Window, sf::Font& fOnt) :window(Window), font(fOnt), grad((sf::Vector2f)window.getSize() / 2.f), ok({ 0,0 }, { (float)window.getSize().x / 8.f, (float)window.getSize().y / 33.f }, "Ok", font) {
        sf::FloatRect okBounds = ok.getGlobalBounds();
        //ok.setOrigin({ okBounds.left + okBounds.width / 2.0f, okBounds.top + okBounds.height / 2.0f });

        CreateRoundedRectangle(rect, { 0,0 }, (sf::Vector2f)window.getSize() / 2.f, 0.15f, 20);
        sf::FloatRect rectBounds = rect.getGlobalBounds();


        grad.move({ rectBounds.width / 2.0f,  rectBounds.height / 2.f });
        rect.setOrigin(rectBounds.left + rectBounds.width / 2.0f, rectBounds.top + rectBounds.height / 2.0f);
        rect.move(rectBounds.width, rectBounds.height);
        rect.setScale(1.1, 1.2);
        ok.move({ rect.getPosition().x - ok.getGlobalBounds().getSize().x / 2.f , rect.getPosition().y + rect.getGlobalBounds().getSize().y / 2.f - 1.325f * ok.getGlobalBounds().getSize().y });

        rect.setOutlineColor(sf::Color::Black);
        rect.setOutlineThickness(-5);
    }

    void move(sf::Vector2f offset) {
        rect.move(offset);
        grad.move(offset);
        ok.move(offset);
    }

    void setPosition(sf::Vector2f pos) {

    }

    void draw(sf::Mouse& mouse) {
        if (moving)
        {
            move((sf::Vector2f)mouse.getPosition() - rect.getPosition() - mouseDiff);
        }

        if (active)
        {
            window.draw(rect);
            window.draw(grad);
            window.draw(ok);
        }
    }

    bool process(sf::Vector2f mousePos) {
        if (!rect.getGlobalBounds().contains(mousePos))
        {
            moving = 0;
            return active;
        }

        if (active)
        {
            if (ok.process(mousePos)) 
                return call();
            else if (grad.handleClick(mousePos));
            else
            {
                mouseDiff = mousePos - rect.getPosition();
                moving = 1;
            }

            return active;
        }
    }

    bool isOpen() {
        return active;
    }

    bool process_released() {
        bool returnVal = moving;
        moving = 0;
        return returnVal;
    }

    sf::Color chosenColor() {
        return grad.getClickedColor();
    }
    bool call() {
        active = !active;
        return active;
    }
};


#endif