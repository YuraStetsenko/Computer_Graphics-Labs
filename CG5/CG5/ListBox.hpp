#ifndef LIST_BOX_H_YURA
#define LIST_BOX_H_YURA

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "func.hpp"

class ListBox {
private:
    sf::ConvexShape shape;
    sf::Font font;
    sf::Text text;
    std::vector<std::string> items;
    int startIndex; // Index of the first visible item
    int maxVisibleItems = 7; // Maximum number of visible items
    int selectedItemIndex = -1; // Index of the selected item

public:
    ListBox() {}
    ListBox(sf::Vector2f size, sf::Vector2f position, int maxVisible, sf::Font &font) : maxVisibleItems(maxVisible), selectedItemIndex(-1) {
        CreateRoundedRectangle(shape, { 0,0 }, size, 0.33, 20);
        shape.setPosition(position);
        shape.setOutlineThickness(2);
        shape.setOutlineColor(sf::Color::Black);

        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::Black);

        startIndex = 0; // Start with the first item
    }

    sf::Vector2f getSize() {
        return shape.getGlobalBounds().getSize();
    }

    sf::Vector2f getPosition() {
        return shape.getPosition();
    }

    void move(sf::Vector2f diff) {
        shape.move(diff);
    }

    void clear() {
        items.clear();
    }

    void addItem(std::string item) {
        items.push_back(item);
    }

    void removeSelectedItem() {
        if (selectedItemIndex < 0)
            return;

        auto it = items.begin();
        std::advance(it, selectedItemIndex);
        items.erase(it);
    }

    void setSelectedIndex(int index) {
        if (index >= -1 && index < items.size()) {
            selectedItemIndex = index;
        }
    }

    int clickedItemIndex(sf::Vector2f mousePos)const {
        if (mousePos.x >= shape.getPosition().x && mousePos.x <= shape.getPosition().x + shape.getGlobalBounds().getSize().x &&
            mousePos.y >= 10 + shape.getPosition().y && mousePos.y <= shape.getPosition().y + shape.getGlobalBounds().getSize().y + text.getGlobalBounds().height * std::min(maxVisibleItems, (int)items.size()))
            for (int i = 1; i <= maxVisibleItems; i++)
                if (mousePos.y <= shape.getPosition().y + 30 * i)
                    return startIndex + i - 1;

        return -1; // Return -1 if no item selected
    }

    void setSelectedItem(std::string newItem) {
        if (selectedItemIndex < 0)
            return;

        items[selectedItemIndex] = newItem;
    }

    int getSelectedIndex()const {
        return selectedItemIndex;
    }

    void scroll(int delta) {
        startIndex += delta;
        if (startIndex < 0) {
            startIndex = 0;
        }
        else if (startIndex + maxVisibleItems > static_cast<int>(items.size())) {
            startIndex = static_cast<int>(items.size()) - maxVisibleItems;
            if (startIndex < 0) {
                startIndex = 0;
            }
        }
    }

    bool isMouseOver(sf::Vector2f mousePosition) const {
        return shape.getGlobalBounds().contains(mousePosition);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);

        for (int i = startIndex; i < std::min(startIndex + maxVisibleItems, static_cast<int>(items.size())); ++i) {
           
            text.setString(items[i]);
            text.setPosition(shape.getPosition().x + 10, shape.getPosition().y + 30 * (i - startIndex) + 10);
            window.draw(text);
        }

        // Highlight the selected item
        if (selectedItemIndex >= 0 && selectedItemIndex < static_cast<int>(items.size())) {
            int highlightIndex = selectedItemIndex - startIndex;
            if (highlightIndex >= 0 && highlightIndex < maxVisibleItems) {
                sf::ConvexShape highlight;// (sf::Vector2f(shape.getGlobalBounds().getSize().x - 2, 30));
                CreateRoundedRectangle(highlight, { 15,0 }, sf::Vector2f(shape.getGlobalBounds().getSize().x - 40, 30), 0.999, 20);
                highlight.setPosition(shape.getPosition().x + 1, shape.getPosition().y + 30 * highlightIndex + 10);
                highlight.setFillColor(sf::Color(200, 200, 200, 64));
                window.draw(highlight);
            }
        }
    }

    std::string getSelectedString() {
        if (selectedItemIndex == -1)
            return "0";

        return items[selectedItemIndex];
    }

    int getItemsCount() {
        return items.size();
    }
};

#endif