#ifndef LAB_2_CG_FUNC_H
#define LAB_2_CG_FUNC_H

#include <SFML\Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>



struct TimeInfo {
	bool direction = 0;
	float manualTimer = 0;
	float lastTimerClock = 0;
	float time_place = 0;
	unsigned evenClockPeriod = 0;
	sf::Clock &timer;
};

constexpr double pi = 3.14159265358979323846;

sf::Vector2f operator*(const sf::Vector2f& left, sf::Vector2f right[2]);

sf::Vector2f operator*(const sf::Vector2f& left, const sf::Vector2f& right);

sf::Vector2f operator/(const sf::Vector2f& left, const sf::Vector2f& right);

std::vector<sf::Vector2f> getPointsInTime(TimeInfo& timeInfo, std::vector<sf::Vector2f>& points, sf::Vector2f changeMatrix[2], float& scaleFactor, float& timeWindow, bool& is_moving);

void CreateRoundedRectangle(sf::ConvexShape& RoundedRect, sf::Vector2f Position, sf::Vector2f Size, float curvature, unsigned pointsPerRoundSide);

sf::ConvexShape CreateShapeByCoordinates(std::vector<sf::Vector2f> coordinates);

float VectorLen(sf::Vector2f vec);

float cos_triangle(float A, float B, float C);

bool loadFont(sf::Font &font);

sf::Vector2f computeBezierPointMatrix(std::vector<sf::Vector2f> control_Points, double t);

sf::Vector2f computeBezierPointRecursion(std::vector<sf::Vector2f> control_Points, double t);

sf::Vector2f computeBezierPointParam(std::vector<sf::Vector2f> control_Points, double t);

unsigned factorial(unsigned x);

long binomial(int n, int k);



#endif

//class ComboBox {
//private:
//    sf::RectangleShape comboBoxRect;
//    sf::Text selectedText;
//    sf::Font font;
//    std::vector<std::string> options;
//    bool expanded;
//    int selectedIndex;
//
//public:
//    ComboBox(const std::vector<std::string>& optionsList, const sf::Vector2f& position)
//        : options(optionsList), expanded(false), selectedIndex(-1) {
//        if (!font.loadFromFile("arial.ttf"))
//            _exit(EXIT_FAILURE);
//
//        comboBoxRect.setSize(sf::Vector2f(220, 30));
//        comboBoxRect.setPosition(position);
//        comboBoxRect.setFillColor(sf::Color(128, 128, 128, 48));
//        comboBoxRect.setOutlineThickness(2);
//        comboBoxRect.setOutlineColor(sf::Color::Black);
//
//        selectedText.setFont(font);
//        selectedText.setCharacterSize(20);
//        selectedText.setFillColor(sf::Color::Black);
//        selectedText.setString("Select N of processes");
//        selectedText.setPosition(position + sf::Vector2f(5, 5));
//    }
//
//    bool handleEvent(const sf::Event& event, sf::RenderWindow& window) {
//        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
//            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
//            if (comboBoxRect.getGlobalBounds().contains(mousePos)) {
//                expanded = !expanded;
//                return true;
//            }
//            else if (expanded)
//            {
//                for (int i = 0; i < options.size(); ++i) {
//                    sf::RectangleShape optionRect;
//                    optionRect.setSize(sf::Vector2f(comboBoxRect.getSize().x, 30));
//                    optionRect.setPosition(comboBoxRect.getPosition().x, comboBoxRect.getPosition().y + (i + 1) * 30);
//                    optionRect.setFillColor(sf::Color::White);
//                    optionRect.setOutlineThickness(1);
//                    optionRect.setOutlineColor(sf::Color::Black);
//                    if (optionRect.getGlobalBounds().contains(mousePos)) {
//                        selectedIndex = i;
//                        selectedText.setString(options[i]);
//                        expanded = false;
//                    }
//                }
//                return true;
//            }
//            else
//                expanded = false;
//        }
//        return 0;
//    }
//
//    void draw(sf::RenderWindow& window) const {
//        window.draw(comboBoxRect);
//        window.draw(selectedText);
//
//        if (expanded) {
//            for (int i = 0; i < options.size(); ++i) {
//                sf::RectangleShape optionRect;
//                optionRect.setSize(sf::Vector2f(comboBoxRect.getSize().x, 30));
//                optionRect.setPosition(comboBoxRect.getPosition().x, comboBoxRect.getPosition().y + (i + 1) * 30);
//                optionRect.setFillColor(sf::Color::White);
//                optionRect.setOutlineThickness(1);
//                optionRect.setOutlineColor(sf::Color::Black);
//                window.draw(optionRect);
//
//                sf::Text optionText;
//                optionText.setFont(font);
//                optionText.setCharacterSize(20);
//                optionText.setFillColor(sf::Color::Black);
//                optionText.setString(options[i]);
//                optionText.setPosition(comboBoxRect.getPosition().x + 5, comboBoxRect.getPosition().y + (i + 1) * 30 + 5);
//                window.draw(optionText);
//            }
//        }
//    }
//
//    int getSelectedIndex() const {
//        return selectedIndex;
//    }
//
//    void setPosition(sf::Vector2f pos) {
//        comboBoxRect.setPosition(pos);
//        selectedText.setPosition(pos + sf::Vector2f(5, 5));
//    }
//};
//
//class ListBox {
//private:
//    sf::ConvexShape shape;
//    sf::Font font;
//    sf::Text text;
//    std::vector<std::string> items;
//    int startIndex; // Index of the first visible item
//    int maxVisibleItems = 7; // Maximum number of visible items
//    int selectedItemIndex = -1; // Index of the selected item
//
//public:
//    ListBox() {}
//    ListBox(sf::Vector2f size, sf::Vector2f position, int maxVisible) : maxVisibleItems(maxVisible), selectedItemIndex(-1) {
//        CreateRoundedRectangle(shape, { 0,0 }, size, 0.33, 20);
//        shape.setPosition(position);
//        //shape.setFillColor(sf::Color::White);
//        shape.setOutlineThickness(2);
//        shape.setOutlineColor(sf::Color::Black);
//
//        font.loadFromFile("arial.ttf");
//
//        startIndex = 0; // Start with the first item
//    }
//
//    sf::Vector2f getSize() {
//        return shape.getGlobalBounds().getSize();
//    }
//
//    sf::Vector2f getPosition() {
//        return shape.getPosition();
//    }
//
//    void move(sf::Vector2f diff) {
//        shape.move(diff);
//    }
//
//    void clear() {
//        items.clear();
//    }
//
//    void addItem(std::string item) {
//        items.push_back(item);
//    }
//
//    void removeSelectedItem() {
//        if (selectedItemIndex < 0)
//            return;
//
//        auto it = items.begin();
//        std::advance(it, selectedItemIndex);
//        items.erase(it);
//    }
//
//    void setSelectedIndex(int index) {
//        if (index >= -1 && index < static_cast<int>(items.size())) {
//            selectedItemIndex = index;
//        }
//    }
//
//    int clickedItemIndex(sf::Vector2f mousePos)const {
//        if (mousePos.x >= shape.getPosition().x && mousePos.x <= shape.getPosition().x + shape.getGlobalBounds().getSize().x &&
//            mousePos.y >= 10 + shape.getPosition().y && mousePos.y <= shape.getPosition().y + shape.getGlobalBounds().getSize().y + text.getGlobalBounds().height * std::min(maxVisibleItems, (int)items.size()))
//            for (int i = 1; i <= maxVisibleItems; i++)
//                if (mousePos.y <= shape.getPosition().y + 30 * i)
//                    return startIndex + i - 1;
//
//        return -1; // Return -1 if no item selected
//    }
//
//    void setSelectedItem(std::string newItem) {
//        if (selectedItemIndex < 0)
//            return;
//
//        items[selectedItemIndex] = newItem;
//    }
//
//    int getSelectedIndex()const {
//        return selectedItemIndex;
//    }
//
//    void scroll(int delta) {
//        startIndex += delta;
//        if (startIndex < 0) {
//            startIndex = 0;
//        }
//        else if (startIndex + maxVisibleItems > static_cast<int>(items.size())) {
//            startIndex = static_cast<int>(items.size()) - maxVisibleItems;
//            if (startIndex < 0) {
//                startIndex = 0;
//            }
//        }
//    }
//
//    bool isMouseOver(sf::Vector2f mousePosition) const {
//        return shape.getGlobalBounds().contains(mousePosition);
//    }
//
//    void draw(sf::RenderWindow& window) {
//        window.draw(shape);
//
//        for (int i = startIndex; i < std::min(startIndex + maxVisibleItems, static_cast<int>(items.size())); ++i) {
//            text.setFont(font);
//            text.setString(items[i]);
//            text.setCharacterSize(20);
//            text.setFillColor(sf::Color::Black);
//            text.setPosition(shape.getPosition().x + 10, shape.getPosition().y + 30 * (i - startIndex) + 10);
//            window.draw(text);
//        }
//
//        // Highlight the selected item
//        if (selectedItemIndex >= 0 && selectedItemIndex < static_cast<int>(items.size())) {
//            int highlightIndex = selectedItemIndex - startIndex;
//            if (highlightIndex >= 0 && highlightIndex < maxVisibleItems) {
//                sf::ConvexShape highlight;// (sf::Vector2f(shape.getGlobalBounds().getSize().x - 2, 30));
//                CreateRoundedRectangle(highlight, { 0,0 }, sf::Vector2f(shape.getGlobalBounds().getSize().x - 2, 30), 0.33, 20);
//                highlight.setPosition(shape.getPosition().x + 1, shape.getPosition().y + 30 * highlightIndex + 10);
//                highlight.setFillColor(sf::Color(200, 200, 200, 64));
//                window.draw(highlight);
//            }
//        }
//    }
//
//    std::string getSelectedString() {
//        if (selectedItemIndex == -1)
//            return "0";
//
//        return items[selectedItemIndex];
//    }
//
//    int getItemsCount() {
//        return items.size();
//    }
//};
//
//class EditText {
//    friend class Menu;
//private:
//    sf::ConvexShape frame;
//    sf::Font font;
//    sf::Text nameText;
//    sf::Text editText;
//    sf::Text vertscore;
//    bool typing = 0;
//
//    static int timeCounter;
//    static std::wstring str;
//    static sf::Clock vertscore_tick;
//    static EditText* current;
//    static std::set<EditText*> All;
//public:
//    
//    ~EditText() {
//        All.erase(this);
//    }
//    EditText() { All.insert(this); }
//    EditText(sf::Vector2f size, int charSize) {
//        if (!loadFont(font))
//            exit(EXIT_FAILURE);
//
//        CreateRoundedRectangle(frame, { 0,0 }, size, 0.15, 20);
//        frame.setOutlineColor(sf::Color::Black);
//        frame.setOutlineThickness(-2);
//
//        nameText.setFillColor(sf::Color::Black);
//        nameText.setCharacterSize(charSize);
//        nameText.move({ 0, -frame.getGlobalBounds().getSize().y + 3 });
//
//        editText.setFillColor(sf::Color::Black);
//        editText.setCharacterSize(charSize);
//        editText.setPosition(frame.getGlobalBounds().getPosition() + sf::Vector2f{0,0 });
//
//        vertscore.setString("|");
//        vertscore.setCharacterSize(charSize-2);
//
//        All.insert(this);
//    }
//
//    void drawVert(sf::RenderWindow &window) {
//        if (timeCounter > 4000000)
//        {
//            timeCounter = 0;
//            vertscore_tick.restart();
//        }
//        if ((int)(vertscore_tick.getElapsedTime().asMilliseconds() / 540) < timeCounter)
//            window.draw(vertscore);
//        else if ((int)(vertscore_tick.getElapsedTime().asMilliseconds() / 540) > timeCounter)
//            timeCounter += 2;
//    }
//
//    void move(sf::Vector2f pos) {
//        setPosititon(getPosition() + pos);
//    }
//
//    void draw(sf::RenderWindow &window) {
//        window.draw(frame);
//        window.draw(editText);
//        window.draw(nameText);
//
//        if (typing) 
//        {
//            vertscore.setPosition(editText.getGlobalBounds().getPosition() + sf::Vector2f{ editText.getGlobalBounds().getSize().x + 2, 0.f });
//            drawVert(window);
//        }
//    }
//
//    std::wstring getNameString() {
//        return nameText.getString();
//    }
//
//
//    std::wstring getEditString() {
//        return str;
//    }
//
//    void setNameString(std::wstring str) {
//        nameText.setString(str);
//    }
//
//    sf::Vector2f getSize() {
//        return frame.getGlobalBounds().getSize();
//    }
//    sf::Vector2f getPosition() {
//        return frame.getGlobalBounds().getPosition();
//    }
//
//    void setEditString(std::wstring str) {
//        editText.setString(str);
//    }
//
//    void setPosititon(sf::Vector2f pos) {
//        sf::Vector2f tmp = frame.getPosition();
//
//        frame.setPosition(pos);
//        tmp = pos - tmp;
//        nameText.move(tmp);
//        editText.move(tmp);
//    }
//
//    void setSize(sf::Vector2f size, int charSize) {
//        sf::Vector2f tmp = frame.getPosition();
//
//        CreateRoundedRectangle(frame, { 0,0 }, size, 0.15, 20);
//
//        frame.setPosition(tmp);
//
//        nameText.setCharacterSize(charSize);
//        editText.setCharacterSize(charSize);
//        vertscore.setCharacterSize(charSize-2);
//    }
//
//    bool isMouseOver(sf::Vector2f mousePos) {
//        if (frame.getGlobalBounds().contains(mousePos))
//            return 1;
//
//        return 0;
//    }
//
//    friend bool processEditTexts(sf::Event event)
//    {
//
//        if (event.type == sf::Event::MouseButtonPressed)
//        {
//            for (auto IT = EditText::All.begin(); IT != EditText::All.end(); IT++)
//                if ((*IT)->isMouseOver({ (float)event.mouseButton.x,(float)event.mouseButton.y }))
//                {
//                    EditText::current = *IT;
//                    EditText::str = EditText::current->getEditString();
//                    return 1;
//                }
//
//            EditText::current = NULL;
//            return 0;
//        }
//        else if (EditText::current == NULL || event.type != sf::Event::TextEntered)
//            return 0;
//
//
//
//        if (event.text.unicode == '\b') {
//            // Backspace
//            if (!EditText::str.empty())
//                EditText::str.pop_back();
//        }
//        else if (
//            (event.text.unicode >= '0' && event.text.unicode <= '9' ||
//                event.text.unicode == '-' && EditText::str.empty() ||
//                event.text.unicode == '.' && !EditText::str.empty() && !std::wcschr((EditText::str.c_str()), '.')) &&
//            !(event.text.unicode >= '0' && event.text.unicode <= '9' && EditText::str.size() == 1 && EditText::str[0] == '0' ||
//                event.text.unicode >= '0' && event.text.unicode <= '9' && EditText::str.size() == 2 && EditText::str[0] == '-' && EditText::str[1] == '0' ||
//                event.text.unicode == '.' && EditText::str.size() == 1 && EditText::str[0] == '-'))
//        {
//            EditText::str += event.text.unicode;
//        }
//        EditText::current->setEditString(EditText::str);
//        if (EditText::current->vertscore.getPosition().x >= EditText::current->getPosition().x + EditText::current->getSize().x)
//        {
//            EditText::str.pop_back();
//            EditText::current->setEditString(EditText::str);
//        }
//
//        return 1;
//    }
//    
//};
//bool processEditTexts(sf::Event event);
//
//
//class Menu {
//private:
//    sf::RenderWindow& window;
//    sf::ConvexShape menuRect;
//    sf::ConvexShape changeButton;
//    sf::ConvexShape addButton;
//    sf::ConvexShape deleteButton;
//    sf::ConvexShape inputFieldX;
//    sf::ConvexShape inputFieldY;
//    ListBox listBox;
//    EditText steps;
//    EditText interval;
//    sf::VertexArray &bezierVerts;
//    sf::CircleShape radioButton;
//    sf::Text changeText;
//    sf::Text addText;
//    sf::Text deleteText;
//    sf::Text inputTextX;
//    sf::Text inputTextY;
//    std::wstring str[2];
//    sf::Font font;
//    int typingIndex = -1;
//    bool show_mesh = 0;
//    bool moving = 0;
//    sf::Vector2f moveDiff;
//    sf::Text vertscore;
//    sf::Clock underscore_tick;
//    int timeCounter = 0;
//
//    bool is_mouseOver(sf::Vector2f mouse, sf::Vector2f position, sf::Vector2f size) {
//        if (mouse.x >= position.x && mouse.x <= position.x + size.x &&
//            mouse.y >= position.y && mouse.y <= position.y + size.y)
//            return 1;
//
//        return 0;
//    }
//
//    void keyEntered(sf::Uint32 ch) {
//        if (typingIndex == -1)
//            return;
//
//        if (ch == '\b') {
//            // Backspace
//            if (!str[typingIndex].empty())
//                str[typingIndex].pop_back();
//        }
//        else if (str[typingIndex].size() < 12 &&
//            (ch >= '0' && ch <= '9' ||
//                ch == '-' && str[typingIndex].empty() ||
//                ch == '.' && !str[typingIndex].empty() && !std::wcschr((str[typingIndex].c_str()), '.')) &&
//            !(ch >= '0' && ch <= '9' && str[typingIndex].size() == 1 && str[typingIndex][0] == '0' ||
//                ch >= '0' && ch <= '9' && str[typingIndex].size() == 2 && str[typingIndex][0] == '-' && str[typingIndex][1] == '0' ||
//                ch == '.' && str[typingIndex].size() == 1 && str[typingIndex][0] == '-'
//                ))
//        {
//            if (typingIndex == 2 && ch == '-')
//                return;
//
//            str[typingIndex] += ch;
//        }
//
//        switch (typingIndex) {
//        case 0:
//            inputTextX.setString(str[0]);
//            if (inputTextX.getGlobalBounds().getSize().x > inputFieldX.getGlobalBounds().getSize().x) {
//                str[0].pop_back();
//                inputTextX.setString(str[0]);
//            }
//            else
//                vertscore.setPosition(inputFieldX.getPosition().x + inputTextX.getGlobalBounds().getSize().x - 7, inputFieldX.getPosition().y - 8);
//            break;
//        case 1:
//            inputTextY.setString(str[1]);
//            if (inputTextY.getGlobalBounds().getSize().x > inputFieldY.getGlobalBounds().getSize().x) {
//                str[1].pop_back();
//                inputTextY.setString(str[2]);
//            }
//            else
//                vertscore.setPosition(inputFieldY.getPosition().x + inputTextY.getGlobalBounds().getSize().x - 7, inputFieldY.getPosition().y - 8);
//            break;
//        }
//    }
//
//    void drawVert() {
//        if (timeCounter > 4000000)
//        {
//            timeCounter = 0;
//            underscore_tick.restart();
//        }
//        if ((int)(underscore_tick.getElapsedTime().asMilliseconds() / 540) < timeCounter)
//            window.draw(vertscore);
//        else if ((int)(underscore_tick.getElapsedTime().asMilliseconds() / 540) > timeCounter)
//            timeCounter += 2;
//    }
//
//public:
//    Menu() = delete;
//    Menu(sf::RenderWindow& Window, sf::VertexArray& refVertArr) :window(Window), bezierVerts(refVertArr)
//    {
//        if (!loadFont(font)) {
//            std::cerr << "Couldn't load font\n";
//            exit(EXIT_FAILURE);
//        }
//
//        CreateRoundedRectangle(menuRect, { 0,0 },{ (float)window.getSize().x / 3.f, (float)window.getSize().y / 4.f}, 0.33, 20);
//        menuRect.setOutlineColor(sf::Color::Black);
//        menuRect.setOutlineThickness(-2);
//        sf::Vector2f menuSize = menuRect.getGlobalBounds().getSize();
//
//        CreateRoundedRectangle(inputFieldX, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
//        inputFieldX.setOutlineColor(sf::Color::Black);
//        inputFieldX.setOutlineThickness(-2);
//        sf::Vector2f inputFldSize = inputFieldX.getGlobalBounds().getSize();
//        inputFieldX.setPosition({ 5 + ((menuSize.x / 4.f) - inputFldSize.x) / 2.f, ((menuSize.y / 2.f) - inputFldSize.y) / 2.f });
//        inputTextX.setFont(font);
//        inputTextX.setFillColor(sf::Color::Black);
//        inputTextX.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
//        inputTextX.setPosition(inputFieldX.getPosition());
//        inputTextX.move({ 3,-5 });
//
//        CreateRoundedRectangle(inputFieldY, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
//        inputFieldY.setOutlineColor(sf::Color::Black);
//        inputFieldY.setOutlineThickness(-2);
//        inputFieldY.setPosition({ 5 + (menuSize.x / 4.f) + ((menuSize.x / 4.f) - inputFldSize.x) / 2.f, ((menuSize.y / 2.f) - inputFldSize.y) / 2.f });
//        inputTextY.setFont(font);
//        inputTextY.setFillColor(sf::Color::Black);
//        inputTextY.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
//        inputTextY.setPosition(inputFieldY.getPosition());
//        inputTextY.move({ 3,-5 });
//
//        CreateRoundedRectangle(changeButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
//        changeButton.setOutlineColor(sf::Color::Black);
//        changeButton.setOutlineThickness(-2);
//        sf::Vector2f setBtnSize = changeButton.getGlobalBounds().getSize();
//        changeButton.setPosition({ 7 + menuSize.x / 6.f + ((menuSize.x / 6.f) - setBtnSize.x) / 2.f,   menuSize.y / 3.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });
//        changeText.setString("Change");
//        changeText.setFillColor(sf::Color::Black);
//        changeText.setFont(font);
//        changeText.setCharacterSize(4*std::min(setBtnSize.x, setBtnSize.y)/5);
//        changeText.setPosition(changeButton.getPosition() + sf::Vector2f({ (setBtnSize.x - changeText.getGlobalBounds().getSize().x) / 2.f, -4 }));
//
//        CreateRoundedRectangle(addButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
//        addButton.setOutlineColor(sf::Color::Black);
//        addButton.setOutlineThickness(-2);
//        addButton.setPosition({ 7 + ((menuSize.x / 6.f) - setBtnSize.x) / 2.f, menuSize.y / 3.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });
//        addText.setString("Add");
//        addText.setFillColor(sf::Color::Black);
//        addText.setFont(font);
//        addText.setCharacterSize(4*std::min(setBtnSize.x, setBtnSize.y)/5);
//        addText.setPosition(addButton.getPosition() + sf::Vector2f({  (setBtnSize.x - addText.getGlobalBounds().getSize().x) / 2.f, -4 }));
//
//        CreateRoundedRectangle(deleteButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
//        deleteButton.setOutlineColor(sf::Color::Black);
//        deleteButton.setOutlineThickness(-2);
//        deleteButton.setPosition({ 7 + 2 * menuSize.x / 6.f + ((menuSize.x / 6.f) - setBtnSize.x) / 2.f, menuSize.y / 3.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });
//        deleteText.setString("Delete");
//        deleteText.setFillColor(sf::Color::Black);
//        deleteText.setFont(font);
//        deleteText.setCharacterSize(4*std::min(setBtnSize.x, setBtnSize.y)/5);
//        deleteText.setPosition(deleteButton.getPosition() + sf::Vector2f({ (setBtnSize.x - deleteText.getGlobalBounds().getSize().x) / 2.f, -4 }));
//
//        vertscore = sf::Text("|", font, std::min(inputFldSize.x, inputFldSize.y) - 5);
//        vertscore.setFillColor(sf::Color::Black);
//        underscore_tick.restart();
//
//        radioButton = sf::CircleShape((float)std::min(menuRect.getGlobalBounds().getSize().x, menuRect.getGlobalBounds().getSize().y) / 22.f);
//        radioButton.setOutlineColor(sf::Color::Black);
//        radioButton.setOutlineThickness(-2);
//        radioButton.setPosition({ ((float)menuRect.getGlobalBounds().getSize().x / 8.f - 2 * radioButton.getRadius()) / 2.f, addButton.getGlobalBounds().getPosition().y + addButton.getGlobalBounds().getSize().y + ((menuRect.getGlobalBounds().getSize().y - (addButton.getPosition().y - menuRect.getPosition().y) - setBtnSize.y)/2.f) -radioButton.getRadius()});
//        
//        listBox = ListBox({ menuRect.getGlobalBounds().getSize().x / 2.1f, menuRect.getGlobalBounds().getSize().y / 1.1f }, { menuRect.getGlobalBounds().getSize().x / 2.f + (menuRect.getGlobalBounds().getSize().x / 2.f - menuRect.getGlobalBounds().getSize().x / 2.1f) / 2.f, (menuRect.getGlobalBounds().getSize().y - menuRect.getGlobalBounds().getSize().y / 1.1f) / 2.f }, 10);
//        interval = EditText({ menuSize.x / 8.f, menuSize.y / 8.4f }, 20);
//        interval.setPosititon(menuRect.getGlobalBounds().getPosition() + sf::Vector2f({10+ menuSize.x *5.f/ 24.f, 2*menuSize.y/3.f }));
//        interval.setNameString(L"interval");
//        steps = EditText({ menuSize.x / 8.f, menuSize.y / 8.4f }, 20);
//        steps.setPosititon(menuRect.getGlobalBounds().getPosition() + sf::Vector2f({20+ menuSize.x / 3.f,  2*menuSize.y/3.f  }));
//        steps.setNameString(L"steps");
//        
//    }
//
//    void updTable() {
//        listBox.clear();
//        for (int i = bezierVerts.getVertexCount(); i; i--)
//            listBox.addItem("   #" + std::to_string(i) + ";   x = " + std::to_string(bezierVerts[i - 1].position.x) + ";   y = " + std::to_string(bezierVerts[i - 1].position.y) + ";");
//    }
//
//    void move(sf::Vector2f diff) {
//        menuRect.move(diff);
//        changeButton.move(diff);
//        addButton.move(diff);
//        deleteButton.move(diff);
//        inputFieldX.move(diff);
//        inputFieldY.move(diff);
//        listBox.move(diff);
//        changeText.move(diff);
//        addText.move(diff);
//        deleteText.move(diff);
//        inputTextX.move(diff);
//        inputTextY.move(diff);
//        radioButton.move(diff);
//        interval.move(diff);
//        steps.move(diff);
//    }
//
//    void draw(sf::Mouse mouse) {
//        if (moving)
//            move(((sf::Vector2f)mouse.getPosition() - menuRect.getPosition()) - moveDiff);
//
//        sf::Text tmp("x", font, std::min(inputFieldX.getGlobalBounds().getSize().x, inputFieldX.getGlobalBounds().getSize().y) - 5);
//        tmp.setFillColor(sf::Color::Black);
//
//        window.draw(menuRect);
//        window.draw(changeButton);
//        window.draw(addButton);
//        window.draw(deleteButton);
//        window.draw(inputFieldX);
//        tmp.setPosition(inputFieldX.getPosition());
//        tmp.move({ (inputFieldX.getGlobalBounds().getSize().x - tmp.getGlobalBounds().getSize().x)/2.f, -40});
//        window.draw(tmp);
//        window.draw(inputFieldY);
//        tmp.setString("y");
//        tmp.setPosition(inputFieldY.getPosition());
//        tmp.move({ (inputFieldX.getGlobalBounds().getSize().x - tmp.getGlobalBounds().getSize().x) / 2.f,-47 });
//        window.draw(tmp);
//        tmp.setString("Mesh");
//        tmp.setCharacterSize( 9*tmp.getCharacterSize() /10);
//        tmp.setPosition(radioButton.getPosition() + sf::Vector2f({radioButton.getRadius()*2,  2}));
//        tmp.move({0,-7 });
//        window.draw(tmp);
//        listBox.draw(window);;
//        window.draw(changeText);
//        window.draw(addText);
//        window.draw(deleteText);
//        window.draw(inputTextX);
//        window.draw(inputTextY);
//        window.draw(radioButton);
//        interval.draw(window);
//        steps.draw(window);
//        if (show_mesh) {
//            radioButton.setFillColor(sf::Color::Black);
//            radioButton.move(radioButton.getGlobalBounds().getSize() / 2.f);
//            radioButton.setScale(0.6, 0.6);
//            radioButton.move(-radioButton.getGlobalBounds().getSize() / 2.f);
//            window.draw(radioButton);
//            radioButton.setFillColor(sf::Color::White);
//            radioButton.move(radioButton.getGlobalBounds().getSize() / 2.f);
//            radioButton.setScale(1, 1);
//            radioButton.move(-radioButton.getGlobalBounds().getSize() / 2.f);
//        }
//
//        if (typingIndex != -1)
//            drawVert();
//    }
//
//    int process(sf::Event& event) {
//        if (processEditTexts(event))
//        {
//            return -1;
//        }
//        else if (event.type == sf::Event::MouseButtonPressed)
//        {
//            if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, menuRect.getPosition(), menuRect.getGlobalBounds().getSize()))
//            {
//                typingIndex = -1;
//                if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, changeButton.getPosition(), changeButton.getGlobalBounds().getSize()) ||
//                    is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, addButton.getPosition(), addButton.getGlobalBounds().getSize()) ||
//                    is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, deleteButton.getPosition(), deleteButton.getGlobalBounds().getSize()))
//                {
//
//
//                    wchar_t* endptr;
//
//                    if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, changeButton.getPosition(), changeButton.getGlobalBounds().getSize()))
//                    {
//                        if (!(str[0] != L"" && str[1] != L""))
//                            return 3;
//
//                        if (listBox.getSelectedIndex() == -1)
//                            return 4;
//
//                        bezierVerts[listBox.getItemsCount() - listBox.getSelectedIndex() - 1].position = { wcstof(str[0].c_str(), &endptr), wcstof(str[1].c_str(), &endptr) };
//                        updTable();
//                    }
//                    else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, addButton.getPosition(), addButton.getGlobalBounds().getSize()))
//                    {
//                        if (!(str[0] != L"" && str[1] != L""))
//                            return 3;
//
//                        bezierVerts.append(sf::Vertex({ wcstof(str[0].c_str(), &endptr), wcstof(str[1].c_str(), &endptr) }, sf::Color::Red));
//                        updTable();
//                    }
//                    else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, deleteButton.getPosition(), deleteButton.getGlobalBounds().getSize()))
//                    {
//                        if (listBox.getSelectedIndex() == -1)
//                            return 4;
//
//                        sf::VertexArray tmp = bezierVerts;
//                        bezierVerts.clear();
//                        for (int i = 0; i < tmp.getVertexCount(); i++)
//                            if (i != listBox.getItemsCount() - listBox.getSelectedIndex() - 1)
//                                bezierVerts.append(tmp[i]);
//                        updTable();
//                    }
//                    return 1;
//                }
//                else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, inputFieldX.getPosition(), inputFieldX.getGlobalBounds().getSize()))
//                {
//                    vertscore.setPosition(inputFieldX.getPosition().x + inputTextX.getGlobalBounds().getSize().x - 6, inputFieldX.getPosition().y - 8);
//                    typingIndex = 0;
//                    return -1;
//                }
//                else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, inputFieldY.getPosition(), inputFieldY.getGlobalBounds().getSize()))
//                {
//                    vertscore.setPosition(inputFieldY.getPosition().x + inputTextY.getGlobalBounds().getSize().x - 6, inputFieldY.getPosition().y - 8);
//                    typingIndex = 1;
//                    return -1;
//                }
//                else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, listBox.getPosition(), listBox.getSize()))
//                {
//                    listBox.setSelectedIndex(listBox.clickedItemIndex({ (float)event.mouseButton.x, (float)event.mouseButton.y }));
//                    return -1;
//                }
//                else if (VectorLen(sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }) - (radioButton.getPosition() + sf::Vector2f({ radioButton.getRadius(), radioButton.getRadius() }))) <= radioButton.getRadius())
//                {
//                    show_mesh = !show_mesh;
//                    return -1;
//                }
//                else {
//                    moveDiff = sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }) - menuRect.getPosition();
//                    moving = 1;
//                    return -1;
//                }
//            }
//        }
//        else if (event.type == sf::Event::MouseButtonReleased)
//        {
//            moving = 0;
//        }
//        else if (event.type == sf::Event::TextEntered) {
//            keyEntered(event.text.unicode);
//        }
//        else if (event.type == sf::Event::KeyPressed)
//        {
//            if (event.key.code == 73)
//                listBox.scroll(-1);
//            else if (event.key.code == 74)
//                listBox.scroll(1);               
//        }
//
//        return 0;
//    }
//
//    void clear() {
//        str[0].clear();
//        str[1].clear();
//
//        inputTextX.setString("");
//        inputTextY.setString("");
//    }
//
//    bool is_mesh() {
//        return show_mesh;
//    }
//};
//
//class MessageBox {
//private:
//    bool active = 0;
//    bool moving_the_box = 0;
//    sf::Vector2f size;
//    sf::Vector2f position = { 0,0 };
//    sf::ConvexShape background;
//    sf::ConvexShape okButton;
//    sf::Text okText;
//    sf::Text message;
//    sf::Vector2f OKsize;
//    sf::Vector2f OKpos;
//    sf::Vector2f MSGsize;
//    sf::Vector2f MSGpos;
//    sf::Vector2f cursorDiff = { 0,0 };
//    void AdjustPositions(sf::Vector2f newPos) {
//        sf::Vector2f diff = newPos - position;
//        position = newPos;
//        OKpos += diff;
//        MSGpos += diff;
//        background.setPosition(newPos);
//        okButton.move(diff);
//        okText.move(diff);
//        message.move(diff);
//    }
//public:
//    MessageBox() = delete;
//    MessageBox(sf::RenderWindow* window, std::wstring Message, sf::Font* font) {
//        size = { window->getSize().x / 4.f,window->getSize().y / 9.f };
//        position = { (window->getSize().x - size.x) / 2, (window->getSize().y - size.y) / 2 };
//
//        CreateRoundedRectangle(background, { 0,0 }, size, 0.33, 15);
//        background.setFillColor(sf::Color::White);
//        background.setOutlineColor(sf::Color::Black);
//        background.setOutlineThickness(-2);
//        background.setPosition(position);
//
//        OKsize = { size.x / 2,size.y / 5 };
//        OKpos = { position.x + (size.x - OKsize.x) / 2, position.y + 3 * (size.y - OKsize.y) / 4 };
//        CreateRoundedRectangle(okButton, { 0,0 }, OKsize, 0.33, 15);
//        okButton.setOutlineColor(sf::Color::Black);
//        okButton.setFillColor(sf::Color(128, 128, 128, 30));
//        okButton.setOutlineThickness(-2);
//        okButton.setPosition(OKpos);
//
//        okText.setFont(*font);
//        okText.setFillColor(sf::Color::Black);
//        okText.setCharacterSize(unsigned(size.y / 6));
//        okText.setString("Ok");
//        okText.setPosition(OKpos.x + (OKsize.x - okText.getGlobalBounds().getSize().x) / 2, OKpos.y + (OKsize.y - okText.getGlobalBounds().getSize().y) / 3 - 5);
//
//        message.setFont(*font);
//        message.setFillColor(sf::Color::Black);
//        message.setCharacterSize(unsigned(size.y / 6));
//        message.setString(Message);
//        message.setPosition(position.x + (size.x - message.getGlobalBounds().getSize().x) / 2, position.y + (size.y - message.getGlobalBounds().getSize().y) / 5);
//    }
//    bool InteractionProc(sf::Event& action) {
//        if (!active)
//            return 0;
//
//        if (action.type == sf::Event::MouseButtonPressed) {
//            if (action.mouseButton.x >= position.x && action.mouseButton.x <= position.x + size.x &&
//                action.mouseButton.y >= position.y && action.mouseButton.y <= position.y + size.y)
//            {
//                if (action.mouseButton.x >= OKpos.x && action.mouseButton.x <= OKpos.x + OKsize.x &&
//                    action.mouseButton.y >= OKpos.y && action.mouseButton.y <= OKpos.y + OKsize.y)
//                {
//                    active = !active;
//                    return 1;
//                }
//                else
//                {
//                    cursorDiff = { action.mouseButton.x - position.x, action.mouseButton.y - position.y };
//                    moving_the_box = 1;
//                    return 1;
//                }
//            }
//        }
//        else if (action.type == sf::Event::MouseButtonReleased)
//        {
//            moving_the_box = 0;
//            return 1;
//        }
//    }
//    void draw(sf::RenderWindow* window, sf::Mouse& mouse) {
//        if (active) {
//            if (moving_the_box) {
//                AdjustPositions((sf::Vector2f)mouse.getPosition() - cursorDiff);
//            }
//
//            window->draw(background);
//            window->draw(okButton);
//            window->draw(okText);
//            window->draw(message);
//        }
//    }
//    void Call() {
//        active = !active;
//    }
//    void setString(std::wstring msg) {
//        message.setString(msg);
//        message.setPosition({ position.x + (size.x - message.getGlobalBounds().getSize().x) / 2.f, (position.y + (size.y / 2.f - message.getGlobalBounds().getSize().y) / 2.f) });
//    }
//};
//
//class Axis {
//private:
//    sf::VertexArray x_axis;
//    sf::VertexArray y_axis;
//    sf::VertexArray bufferShape;
//    sf::Text bufferText;
//
//    sf::Vector2f axis_centre_pos;
//    sf::Vector2f centres_diff;
//    sf::Vector2f mouse_diff;
//
//    bool moving_the_axis = 0;
//    float M = 30;
//
//public:
//    const float min_M = 10;
//    const float max_M = 20000;
//    float getM()const { return M; }
//    sf::Vector2f getCentre()const { return axis_centre_pos; }
//
//    Axis() = delete;
//    Axis(sf::RenderWindow* window, sf::Font& font) {
//        axis_centre_pos = { (float)window->getSize().x / 2, (float)window->getSize().y / 2 };
//        x_axis.append(sf::Vertex({ 0,(float)window->getSize().y / 2 }, sf::Color::Black));
//        x_axis.append(sf::Vertex({ (float)window->getSize().x,(float)window->getSize().y / 2 }, sf::Color::Black));
//        x_axis.setPrimitiveType(sf::LinesStrip);
//        y_axis.append(sf::Vertex({ (float)window->getSize().x / 2, 0 }, sf::Color::Black));
//        y_axis.append(sf::Vertex({ (float)window->getSize().x / 2,(float)window->getSize().y }, sf::Color::Black));
//        y_axis.setPrimitiveType(sf::LinesStrip);
//
//        bufferShape.setPrimitiveType(sf::LinesStrip);
//        bufferShape.append(sf::Vertex({ 0,0 }, sf::Color::Black));
//        bufferShape.append(sf::Vertex({ 0,0 }, sf::Color::Black));
//        bufferText.setFillColor(sf::Color::Black);
//        bufferText.setFont(font);
//    }
//
//
//    void draw(sf::RenderWindow* window, sf::Mouse& mouse, bool show_mesh) {
//        if (moving_the_axis)
//        {
//            axis_centre_pos = (sf::Vector2f)mouse.getPosition() - mouse_diff;
//            x_axis[0].position = sf::Vector2f({ 0, axis_centre_pos.y });
//            x_axis[1].position = sf::Vector2f({ (float)window->getSize().x, axis_centre_pos.y });
//            y_axis[0].position = sf::Vector2f({ axis_centre_pos.x, 0 });
//            y_axis[1].position = sf::Vector2f({ axis_centre_pos.x,(float)window->getSize().y });
//        }
//
//        window->draw(x_axis);
//        window->draw(y_axis);
//        x_axis[0].position += { 0, 1 };
//        x_axis[1].position += { 0, 1 };
//        y_axis[0].position += { 1, 0 };
//        y_axis[1].position += { 1, 0 };
//        window->draw(x_axis);
//        window->draw(y_axis);
//        x_axis[0].position += { 0, -2 };
//        x_axis[1].position += { 0, -2 };
//        y_axis[0].position += { -2, 0 };
//        y_axis[1].position += { -2, 0 };
//        window->draw(x_axis);
//        window->draw(y_axis);
//        x_axis[0].position += { 0, 1 };
//        x_axis[1].position += { 0, 1 };
//        y_axis[0].position += { 1, 0 };
//        y_axis[1].position += { 1, 0 };
//
//        //bufferShape.setSize({ 16, 1 });
//        bufferText.setCharacterSize((int)(M / 2.0));
//        bufferText.setFillColor(sf::Color::Black);
//        bufferText.setString(std::to_string(1));
//        if (axis_centre_pos.x > -(bufferText.getGlobalBounds().getSize().x + 2) || axis_centre_pos.x < window->getSize().x)
//        {
//            for (int max = window->getSize().y, midX = axis_centre_pos.x, y = axis_centre_pos.y + M, i = -1; y <= max; y += M, i--)
//            {
//                if (show_mesh) {
//                    bufferShape[0].position = sf::Vector2f({ 0, (float)y });
//                    bufferShape[1].position = sf::Vector2f({ (float)window->getSize().x, (float)y });
//                }
//                else {
//                    bufferShape[0].position = sf::Vector2f({ (float)(midX - 8), (float)y });
//                    bufferShape[1].position = sf::Vector2f({ (float)(midX + 8), (float)y });
//                }
//                bufferText.setString(std::to_string(i));
//                bufferText.setPosition({ (float)(midX + 7), (float)(y - bufferText.getGlobalBounds().getSize().y + 12) });
//                window->draw(bufferText);
//                window->draw(bufferShape);
//            }
//            for (int midX = axis_centre_pos.x, y = axis_centre_pos.y - M, i = 1; y >= 0; y -= M, i++)
//            {
//                if (show_mesh) {
//                    bufferShape[0].position = sf::Vector2f({ 0, (float)y });
//                    bufferShape[1].position = sf::Vector2f({ (float)window->getSize().x, (float)y });
//                }
//                else {
//                    bufferShape[0].position = sf::Vector2f({ (float)(midX - 8), (float)y });
//                    bufferShape[1].position = sf::Vector2f({ (float)(midX + 8), (float)y });
//                }
//                bufferText.setPosition({ (float)(midX + 12), (float)(y - bufferText.getGlobalBounds().getSize().y + 12) });
//                bufferText.setString(std::to_string(i));
//                window->draw(bufferText);
//                window->draw(bufferShape);
//            }
//        }
//
//        bufferText.setPosition({ axis_centre_pos.x - 60, 5 });
//        bufferText.setString("y");
//        bufferText.setCharacterSize(55);
//        window->draw(bufferText);
//
//        bufferText.setCharacterSize((int)(M / 2.0));
//        bufferText.setString(std::to_string(1));
//        if (axis_centre_pos.y > -(bufferText.getGlobalBounds().getSize().y + 2) || axis_centre_pos.y < window->getSize().y)
//        {
//            float x = axis_centre_pos.x, midY = axis_centre_pos.y;
//            for (int max = window->getSize().x, i = 0; x <= max; x += M, i++)
//            {
//                if (show_mesh) {
//                    bufferShape[0].position = sf::Vector2f({ x, 0 });
//                    bufferShape[1].position = sf::Vector2f({ x, (float)window->getSize().x });
//                }
//                else {
//                    bufferShape[0].position = sf::Vector2f({ x, midY - 8 });
//                    bufferShape[1].position = sf::Vector2f({ x, midY + 8 });
//                }
//                bufferText.setPosition({ x + 2, (float)(midY + 2) });
//                bufferText.setString(std::to_string(i));
//                window->draw(bufferText);
//                window->draw(bufferShape);
//            }
//            x = 1 + axis_centre_pos.x - M;
//            for (int i = -1; x >= 0; x -= M, i--)
//            {
//                if (show_mesh) {
//                    bufferShape[0].position = sf::Vector2f({ x, 0 });
//                    bufferShape[1].position = sf::Vector2f({ x, (float)window->getSize().x });
//                }
//                else {
//                    bufferShape[0].position = sf::Vector2f({ x, midY - 8 });
//                    bufferShape[1].position = sf::Vector2f({ x, midY + 8 });
//                }
//                bufferText.setPosition({ x + 2, midY + 2 });
//                bufferText.setString(std::to_string(i));
//                window->draw(bufferText);
//                window->draw(bufferShape);
//            }
//        }
//
//        bufferText.setPosition({ (float)(window->getSize().x - 75), axis_centre_pos.y - 100 });
//        bufferText.setString("x");
//        bufferText.setCharacterSize(65);
//        window->draw(bufferText);
//
//    }
//
//
//    bool proc(sf::RenderWindow& window, sf::Event& event) {
//        if (event.type == sf::Event::MouseButtonPressed) {
//            //std::cout << event.mouseButton.x << ", " << event.mouseButton.y << "\n";
//            mouse_diff = { (float)event.mouseButton.x, (float)event.mouseButton.y };
//            mouse_diff -= axis_centre_pos;
//            moving_the_axis = 1;
//            return 1;
//        }
//        else if (event.type == sf::Event::MouseButtonReleased) {
//            moving_the_axis = 0;
//            return 1;
//        }
//        else if (event.type == sf::Event::MouseWheelScrolled) {
//
//            centres_diff = { (float)event.mouseWheelScroll.x, (float)event.mouseWheelScroll.y };
//            centres_diff -= axis_centre_pos;
//            centres_diff /= M;
//
//            if (event.mouseWheelScroll.delta < 0) {
//                if (M > min_M)
//                    M /= 1.1;
//            }
//            else
//                if (M < max_M)
//                    M *= 1.1;
//
//            axis_centre_pos = sf::Vector2f({ (float)event.mouseWheelScroll.x, (float)event.mouseWheelScroll.y }) - M * centres_diff;
//            x_axis[0].position = sf::Vector2f({ 0, axis_centre_pos.y });
//            x_axis[1].position = sf::Vector2f({ (float)window.getSize().x, axis_centre_pos.y });
//            y_axis[0].position = sf::Vector2f({ axis_centre_pos.x, 0 });
//            y_axis[1].position = sf::Vector2f({ axis_centre_pos.x,(float)window.getSize().y });
//        }
//
//        return 0;
//    }
//};
//
//class Bezier {
//private:
//    sf::VertexArray controlPoints;
//    sf::VertexArray drawnPoints;
//
//    unsigned PointsToPlot;
//    sf::Color curveColor;
//    sf::Color controlColor;
//    sf::Clock pressed0at;
//    sf::Clock pressed1at;
//    bool adding_new_point = 1;
//    int fncIndx = 0;
//
//    sf::CircleShape marker = sf::CircleShape(5.f);
//
//    sf::Vector2f(*pBzrFunc[3])(std::vector<sf::Vector2f>, double) = { computeBezierPointRecursion, computeBezierPointMatrix, computeBezierPointParam };
//    
//    int getTimerClock() {
//        return pressed0at.getElapsedTime().asMilliseconds();
//    }
//    int coeffMatrix(std::vector<std::vector<float>> &Matrix, double t, int i1, int j1, int i2, int j2) {
//        int n = controlPoints.getVertexCount() - 1;
//
//        if (i1 < 0 || i1 > n || i2 < 0 || i2 > n ||
//            j1 < 0 || j1 > n || j2 < 0 || j2 > n)
//            return 0;
//
//        int returnVal = 1;
//        if (i1 < i2 || j1 < j2) {
//            returnVal = -1;
//
//            if (i1 < i2)
//                std::swap(i1, i2);
//            if (j1 < j2)
//                std::swap(j1, j2);
//        }
//
//
//        // Створюємо матрицю коефіцієнтів Бернштейна
//        std::vector<std::vector<float>> B(n + 1, std::vector<float>(n + 1, 0.0f));
//
//
//        // Ініціалізуємо перший стовпець матриці як 1
//        for (int i = 0; i <= n; ++i)
//            B[i][0] = 1.0f;
//
//
//        // Обчислюємо решту матриці Бернштейна
//        for (int j = 1; j <= n; ++j)
//            for (int i = 0; i <= n - j; ++i)
//                B[i][j] = (1 - t) * B[i][j - 1] + t * B[i + 1][j - 1];
//
//
//        //Переміщаємо блок матриці у зовнішній масив
//        Matrix.clear();
//        for (int i = i1, i_M = 0; i <= i2; i++, i_M++) {
//            //створили рядок
//            Matrix.push_back(std::vector<float>());
//
//            //заповнили рядок
//            for (int j = j1; j <= j2; j++)
//                Matrix[i_M].push_back(B[i][j]);
//        }
//
//        return returnVal;
//    }
//public:
//    Bezier() = delete;
//    Bezier(std::vector<sf::Vector2f> points, sf::Color CurveColor, sf::Color ControlColor, unsigned PtsToPlot): curveColor (CurveColor), controlColor (ControlColor), PointsToPlot (PtsToPlot) {
//        
//        if (PtsToPlot < 3)
//            PtsToPlot = 3;
//        
//        controlPoints.setPrimitiveType(sf::LinesStrip);
//        drawnPoints.setPrimitiveType(sf::LinesStrip);
//        marker.setFillColor(ControlColor);
//
//        if (points.size() == 0)
//            return;
//
//
//        for (auto IT = points.begin(); IT != points.end(); IT++)
//            controlPoints.append(sf::Vertex(*IT, sf::Color::Red));
//
//        double t;
//        for (int i = 0; i <= PtsToPlot; i++) {
//            t = i / (double)PtsToPlot;
//            drawnPoints.append((*pBzrFunc[fncIndx])(points, t));
//        }
//    }
//
//    void AddNewPoint(sf::Vector2f point, unsigned pos) {
//        if (pos >= controlPoints.getVertexCount() && controlPoints.getVertexCount() != 0)
//            return;
//
//        if (controlPoints.getVertexCount() == 0) {
//            recalculateDrawn({ point });
//            return;
//        }
//
//
//        std::vector<sf::Vector2f> NewCtrlPoints;
//        for (int i = 0, k = 0; i < controlPoints.getVertexCount() + 1; i++)
//            if (i != pos + 1)
//                NewCtrlPoints.push_back(controlPoints[k++].position);
//            else
//                NewCtrlPoints.push_back(point);
//
//
//        recalculateDrawn(NewCtrlPoints);
//
//    }
//    void RemovePoint(unsigned pos) {
//        if (pos >= controlPoints.getVertexCount())
//            return;
//        if (controlPoints.getVertexCount() == 1) {
//            controlPoints.clear();
//            drawnPoints.clear();
//            return;
//        }
//
//        std::vector<sf::Vector2f> NewCtrlPoints;
//        for (int i = 0; i < controlPoints.getVertexCount(); i++)
//            if (i != pos)
//                NewCtrlPoints.push_back(controlPoints[i].position);
//
//
//        recalculateDrawn(NewCtrlPoints);
//
//    }
//
//    //Recalculates by its own control points
//    void recalculateDrawn() {
//        if (!controlPoints.getVertexCount()) {
//            controlPoints.clear();
//            drawnPoints.clear();
//            return;
//        }
//
//        std::vector<sf::Vector2f> NewCtrlPoints;
//        for (int i = 0; i < controlPoints.getVertexCount(); i++)
//            NewCtrlPoints.push_back(controlPoints[i].position);
//
//
//        drawnPoints.clear();
//        double t;
//        for (int i = 0; i <= PointsToPlot; i++) {
//            t = i / (double)PointsToPlot;
//            drawnPoints.append({ (*pBzrFunc[fncIndx])(NewCtrlPoints, t), curveColor });
//        }
//
//    }
//    //Recalculates by inputed control points
//    void recalculateDrawn(std::vector<sf::Vector2f> NewCtrlPoints) {
//        if (!NewCtrlPoints.size()) {
//            drawnPoints.clear();
//            controlPoints.clear();
//            return;
//        }
//
//
//        drawnPoints.clear();
//        double t;
//        for (int i = 0; i <= PointsToPlot; i++) {
//            t = i / (double)PointsToPlot;
//            drawnPoints.append({ (*pBzrFunc[fncIndx])(NewCtrlPoints, t), curveColor });
//        }
//
//        controlPoints.clear();
//        for (int i = 0; i < NewCtrlPoints.size(); i++)
//            controlPoints.append({ NewCtrlPoints[i], controlColor});
//    }
//
//    sf::VertexArray& getControlPoints() {
//        return controlPoints;
//    }
//    sf::VertexArray& getDrawnPoints() {
//        return drawnPoints;
//    }
//
//    void changeCalculationMethod() {
//        fncIndx = (fncIndx + 1) % 3;
//    }
//
//    void draw(sf::RenderWindow* window, int M, sf::Vector2f axis_centre) {
//        sf::VertexArray TMPcontrolPoints = controlPoints;
//        sf::VertexArray TMPdrawnPoints = drawnPoints;
//        for (int i = 0; i < TMPcontrolPoints.getVertexCount(); i++)
//        {
//            TMPcontrolPoints[i].position.x *= M;
//            TMPcontrolPoints[i].position.y *= -M;
//            TMPcontrolPoints[i].position += axis_centre; //+ sf::Vector2f({ (float)window->getSize().x / 2, (float)window->getSize().y / 2 }) ;
//            marker.setPosition(TMPcontrolPoints[i].position - sf::Vector2f({ 5.f,5.f }));
//            window->draw(marker);
//        }
//        for (int i = 0; i < TMPdrawnPoints.getVertexCount(); i++)
//        {
//            TMPdrawnPoints[i].position.x *= M;
//            TMPdrawnPoints[i].position.y *= -M;
//            TMPdrawnPoints[i].position += axis_centre; //+ sf::Vector2f({ (float)window->getSize().x / 2, (float)window->getSize().y / 2 });
//        }
//        window->draw(TMPdrawnPoints);
//        window->draw(TMPcontrolPoints);
//    }
//
//    bool proc(sf::Window* window, int M, sf::Vector2f axis_centre, sf::Event event) {
//        if (adding_new_point)
//        {
//            if (event.type == sf::Event::MouseButtonPressed)
//            {
//                if (event.mouseButton.button == 0)
//                    pressed0at.restart();
//                else if (event.mouseButton.button == 1)
//                    pressed1at.restart();
//            }
//            else if (event.type == sf::Event::MouseButtonReleased)
//            {
//                if (event.mouseButton.button == 0) {
//                    if (pressed0at.getElapsedTime().asMilliseconds() < TIMEWINDOW_TO_SET_POINT)
//                    {
//                        AddNewPoint({ ((float)event.mouseButton.x - axis_centre.x) / M,-(((float)event.mouseButton.y - axis_centre.y) / M) }, controlPoints.getVertexCount() - 1);
//                        return 1;
//                    }
//                }
//                else if (event.mouseButton.button == 1) {
//                    if (pressed1at.getElapsedTime().asMilliseconds() < TIMEWINDOW_TO_SET_POINT)
//                    {
//                        RemovePoint(controlPoints.getVertexCount() - 1);
//                        return 1;
//                    }
//                }
//            }
//        }
//   
//        return 0;
//    }
//};
//
