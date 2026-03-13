#ifndef COMBO_BOX_H_YURA
#define COMBO_BOX_H_YURA

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "func.hpp"

class ComboBox {
private:
    sf::RectangleShape comboBoxRect;
    sf::Text selectedText;
    sf::Font font;
    std::vector<std::string> options;
    bool expanded;
    int selectedIndex;

public:
    ComboBox(const std::vector<std::string>& optionsList, const sf::Vector2f& position, sf::Font &font)
        : options(optionsList), expanded(false), selectedIndex(-1) {

        comboBoxRect.setSize(sf::Vector2f(220, 30));
        comboBoxRect.setPosition(position);
        //comboBoxRect.setFillColor(sf::Color(128, 128, 128, 48));
        comboBoxRect.setOutlineThickness(2);
        comboBoxRect.setOutlineColor(sf::Color::Black);

        selectedText.setFont(font);
        selectedText.setCharacterSize(20);
        selectedText.setFillColor(sf::Color::Black);
        if (optionsList.size()) 
        {
            selectedText.setString(options[0]);
            selectedIndex = 0;
        }
        else
            selectedText.setString("Select an option");
        selectedText.setPosition(position + sf::Vector2f(5, 5));
    }

    void move(sf::Vector2f diff) {
        comboBoxRect.move(diff);
        selectedText.move(diff);
    }

    void setOptionsList(std::vector<std::string> optionsList){
        options = optionsList;
    }

    int handleEvent(const sf::Event& event) {
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) 
        {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
            if (comboBoxRect.getGlobalBounds().contains(mousePos)) {
                expanded = !expanded;
                return -1;
            }
            else if (expanded)
            {
                sf::RectangleShape optionRect;
                optionRect.setSize(sf::Vector2f(comboBoxRect.getSize().x, 30));
                for (int i = 0, ipos = 0; i < options.size(); ++i) 
                {   
                    if (i != selectedIndex)
                    {
                        optionRect.setPosition(comboBoxRect.getPosition().x, comboBoxRect.getPosition().y + (ipos++ + 1) * 30);
                        if (optionRect.getGlobalBounds().contains(mousePos))
                        {
                            selectedIndex = i;
                            selectedText.setString(options[i]);
                            expanded = 0;
                            return 1;
                        }
                    }
                }
                return 0;
            }
            else
                expanded = 0;
        }
        return 0;
    }

    void draw(sf::RenderWindow& window, sf::Mouse &mouse) {
        bool onSelect = 0;
        if (comboBoxRect.getGlobalBounds().contains((sf::Vector2f)mouse.getPosition())) {
            comboBoxRect.setFillColor(sf::Color(200, 200, 200));
            onSelect = 1;
        }
        else {
            comboBoxRect.setFillColor(sf::Color::White);
            onSelect = 0;
        }

        selectedText.setPosition(comboBoxRect.getPosition() + sf::Vector2f(5, 2));
        if (getSelectedIndex() > -1 && getSelectedIndex() < options.size())
            selectedText.setString(options[getSelectedIndex()]);
        else  if (options.size() > 0)
            selectedText.setString(options[0]);
        else
            selectedText.setString("Select an option");
        window.draw(comboBoxRect);
        window.draw(selectedText);

        
        if (expanded) 
        {
            expanded = 0;
            sf::RectangleShape optionRect;
            optionRect.setSize(sf::Vector2f(comboBoxRect.getSize().x, 30));     
            optionRect.setOutlineThickness(1);
            optionRect.setOutlineColor(sf::Color::Black);
            for (int i = 0, ipos = 0; i < options.size(); ++i) 
            {
                if (i != selectedIndex) 
                {
                    optionRect.setPosition(comboBoxRect.getPosition().x, comboBoxRect.getPosition().y + (ipos + 1) * 30);
                    if (optionRect.getGlobalBounds().contains((sf::Vector2f)mouse.getPosition()))
                    {
                        optionRect.setFillColor(sf::Color(200, 200, 200));
                        expanded = 1;
                    }
                    else
                        optionRect.setFillColor(sf::Color::White);
                    selectedText.setPosition(comboBoxRect.getPosition().x, comboBoxRect.getPosition().y + (ipos + 1) * 30);
                    selectedText.setString(options[i]);
                    selectedText.setPosition(comboBoxRect.getPosition().x + 5, comboBoxRect.getPosition().y + (ipos++ + 1) * 30 + 5);
                    window.draw(optionRect);
                    window.draw(selectedText);
                }
            }

                expanded |= onSelect;
        }

    }

    int getSelectedIndex() const {
        return selectedIndex;
    }

    void setPosition(sf::Vector2f pos) {
        comboBoxRect.setPosition(pos);
        selectedText.setPosition(pos + sf::Vector2f(5, 2));
    }
};


#endif