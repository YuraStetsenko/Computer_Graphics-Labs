#ifndef MENU_H_YURA
#define MENU_H_YURA

#include <SFML/Graphics.hpp>
#include <string>
#include "func.hpp"
#include "EditText.hpp"
#include "ComboBox.hpp"
#include "ListBox.hpp"


class Menu {
private:
    sf::RenderWindow& window;
    sf::ConvexShape menuRect;
    EditText* coordTexts[8]{NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};
    sf::ConvexShape startStopButton;
    sf::CircleShape radioButton;
    sf::Text startStopText;
    sf::Text radioButtonText;
    sf::Font font;
    bool show_mesh = false;
    bool moving = false;
    sf::Vector2f moveDiff;

    bool is_mouseOver(sf::Vector2f mouse, sf::Vector2f position, sf::Vector2f size) {
        if (mouse.x >= position.x && mouse.x <= position.x + size.x &&
            mouse.y >= position.y && mouse.y <= position.y + size.y)
            return 1;

        return 0;
    }

public:
    Menu() = delete;
    ~Menu() {
        for (int i = 0; i < 6; i++)
            delete coordTexts[i];
    }
    Menu(sf::RenderWindow& Window, sf::Font& font) : window(Window), font(font)   
    {
        CreateRoundedRectangle(menuRect, { 0,0 }, { (float)window.getSize().x / 7.f, (float)window.getSize().y / 3.f }, 0.33, 20);
        menuRect.setOutlineColor(sf::Color::Black);
        menuRect.setOutlineThickness(-2);
        sf::Vector2f menuSize = menuRect.getGlobalBounds().getSize();

        float editTextWidth = (float)window.getSize().x / 24.f;
        float pairWidth = editTextWidth * 2 + 20; // 20 is the space between the two edit texts in a pair
        float startX = (menuSize.x - pairWidth) / 2.f;

        for (int i = 0; i < 3; ++i) {
            coordTexts[2 * i] = new EditText({ editTextWidth,  (float)window.getSize().y / 66.f }, 20, font);
            coordTexts[2 * i + 1] = new EditText({ editTextWidth,  (float)window.getSize().y / 66.f }, 20, font);

            coordTexts[2 * i]->setPosititon(menuRect.getPosition() + sf::Vector2f({ startX, 20.f + 60.f * i }));
            coordTexts[2 * i]->setNameString(L"X" + std::to_wstring(i + 1));
            coordTexts[2 * i + 1]->setPosititon(menuRect.getPosition() + sf::Vector2f({ startX + editTextWidth + 20, 20.f + 60.f * i }));
            coordTexts[2 * i + 1]->setNameString(L"Y" + std::to_wstring(i + 1));
        }
        coordTexts[6] = new EditText({ editTextWidth,  (float)window.getSize().y / 66.f }, 20, font);
        coordTexts[7] = new EditText({ editTextWidth,  (float)window.getSize().y / 66.f }, 20, font);

        coordTexts[6]->setPosititon(menuRect.getPosition() + sf::Vector2f({ startX, 20.f + 60.f * 3 }));
        coordTexts[6]->setNameString(L"Time Taken");
        coordTexts[7]->setPosititon(menuRect.getPosition() + sf::Vector2f({ startX + editTextWidth + 20, 20.f + 60.f * 3 }));
        coordTexts[7]->setNameString(L"Scale Factor");

        startStopText.setString("Start/Stop Moving");
        startStopText.setFont(font);
        startStopText.setCharacterSize(24);
        float buttonWidth = startStopText.getGlobalBounds().width + 20.0f; // Adding padding

        CreateRoundedRectangle(startStopButton, { 0,0 }, { buttonWidth, menuSize.y / 8.f }, 0.33, 20);
        startStopButton.setOutlineColor(sf::Color::Black);
        startStopButton.setOutlineThickness(-2);
        startStopButton.setPosition({ (menuSize.x - buttonWidth) / 2.f, menuSize.y - 60 });

        startStopText.setFillColor(sf::Color::Black);
        startStopText.setPosition(startStopButton.getPosition() + sf::Vector2f({ 10.f, 10.f }));

        radioButton = sf::CircleShape(10);
        radioButton.setOutlineColor(sf::Color::Black);
        radioButton.setOutlineThickness(2);
        radioButton.setPosition({ 20, 260 });

        radioButtonText.setString("Show Mesh");
        radioButtonText.setFillColor(sf::Color::Black);
        radioButtonText.setFont(font);
        radioButtonText.setCharacterSize(24);
        radioButtonText.setPosition(radioButton.getPosition() + sf::Vector2f({ 30, -5 }));
    }


    std::vector<float> getParams() {
        wchar_t* end = NULL;
        std::vector<float> params;

        for (int i = 0; i < 8; i++) 
        {
            if (coordTexts[i]->getEditString() == L"" || coordTexts[i]->getEditString() == L"-")
                return std::vector<float>();
            else
                params.push_back(std::stod(coordTexts[i]->getEditString().c_str()));
        }

        return params;
    }

    void move(sf::Vector2f diff) {
        menuRect.move(diff);
        startStopButton.move(diff);
        radioButton.move(diff);
        startStopText.move(diff);
        radioButtonText.move(diff);
        for (int i = 0; i < 8; i++) 
            coordTexts[i]->move(diff);
    }

    void draw() {
        window.draw(menuRect);
        for (int i = 0; i < 8; i++)
            coordTexts[i]->draw(window);
        window.draw(startStopButton);
        window.draw(startStopText);
        window.draw(radioButton);
        window.draw(radioButtonText);
        if (show_mesh) {
            sf::CircleShape innerCircle = radioButton;
            innerCircle.setFillColor(sf::Color::Black);
            innerCircle.setRadius(5);
            innerCircle.setPosition(radioButton.getPosition() + sf::Vector2f({ 5, 5 }));
            window.draw(innerCircle);
        }
    }
    

    int process(sf::Event& event) {
        if (processEditTexts(event)) {
            return 3;
        }
        else if (event.type == sf::Event::MouseButtonPressed) {
            if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, startStopButton.getPosition(), startStopButton.getGlobalBounds().getSize())) {
                return 1; // Start/Stop button clicked
            }
            else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, radioButton.getPosition(), { radioButton.getRadius() * 2, radioButton.getRadius() * 2 })) {
                show_mesh = !show_mesh;
                return 2; // Radio button clicked
            }
            else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, menuRect.getPosition(), menuRect.getGlobalBounds().getSize())) {
                moveDiff = sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }) - menuRect.getPosition();
                moving = true;
                return -1;
            }
        }
        else if (event.type == sf::Event::MouseButtonReleased) {
            moving = false;
        }
        else if (event.type == sf::Event::MouseMoved && moving) {
            sf::Vector2f newPosition = sf::Vector2f({ (float)event.mouseMove.x, (float)event.mouseMove.y }) - moveDiff;
            move(newPosition - menuRect.getPosition());
            return 4;
        }
        return 0;
    }

    void clear() {
        for (int i = 0; i < 6; i++)
            coordTexts[i]->clear();
    }

    bool is_mesh() {
        return show_mesh;
    }
};


#endif