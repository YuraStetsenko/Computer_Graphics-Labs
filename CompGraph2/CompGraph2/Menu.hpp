#ifndef MENU_H_YURA
#define MENU_H_YURA

#include <SFML/Graphics.hpp>
#include <string>
#include "func.hpp"




class Menu {
private:
    sf::RenderWindow& window;
    sf::ConvexShape menuRect;
    sf::ConvexShape buildButton;
    sf::ConvexShape changeButton;
    sf::ConvexShape addButton;
    sf::ConvexShape deleteButton;
    sf::ConvexShape inputFieldX;
    sf::ConvexShape inputFieldY;
    ComboBox comboBox;
    ListBox listBox;
    EditText steps;
    EditText interval1;
    EditText interval2;
    EditText i1;
    EditText i2;
    EditText j1;
    EditText j2;
    sf::VertexArray& bezierControlVerts;
    sf::VertexArray& bezierDrawnVerts;
    sf::CircleShape radioButton;
    sf::Text tmp;
    sf::Text changeText;
    sf::Text addText;
    sf::Text deleteText;
    sf::Text inputTextX;
    sf::Text inputTextY;
    std::wstring str[2];
    sf::Font font;
    int typingIndex = -1;
    bool show_mesh = 0;
    bool moving = 0;
    bool menuState = 0;
    sf::Vector2f moveDiff;
    sf::Text vertscore;
    sf::Clock underscore_tick;
    int timeCounter = 0;

    bool is_mouseOver(sf::Vector2f mouse, sf::Vector2f position, sf::Vector2f size) {
        if (mouse.x >= position.x && mouse.x <= position.x + size.x &&
            mouse.y >= position.y && mouse.y <= position.y + size.y)
            return 1;

        return 0;
    }

    void keyEntered(sf::Uint32 ch) {
        if (typingIndex == -1)
            return;

        if (ch == '\b') {
            // Backspace
            if (!str[typingIndex].empty())
                str[typingIndex].pop_back();
        }
        else if (str[typingIndex].size() < 12 &&
            (ch >= '0' && ch <= '9' ||
                ch == '-' && str[typingIndex].empty() ||
                ch == '.' && !str[typingIndex].empty() && !std::wcschr((str[typingIndex].c_str()), '.')) &&
            !(ch >= '0' && ch <= '9' && str[typingIndex].size() == 1 && str[typingIndex][0] == '0' ||
                ch >= '0' && ch <= '9' && str[typingIndex].size() == 2 && str[typingIndex][0] == '-' && str[typingIndex][1] == '0' ||
                ch == '.' && str[typingIndex].size() == 1 && str[typingIndex][0] == '-'
                ))
        {
            if (typingIndex == 2 && ch == '-')
                return;

            str[typingIndex] += ch;
        }

        switch (typingIndex) {
        case 0:
            inputTextX.setString(str[0]);
            if (inputTextX.getGlobalBounds().getSize().x > inputFieldX.getGlobalBounds().getSize().x) {
                str[0].pop_back();
                inputTextX.setString(str[0]);
            }
            else
                vertscore.setPosition(inputFieldX.getPosition().x + inputTextX.getGlobalBounds().getSize().x - 7, inputFieldX.getPosition().y - 8);
            break;
        case 1:
            inputTextY.setString(str[1]);
            if (inputTextY.getGlobalBounds().getSize().x > inputFieldY.getGlobalBounds().getSize().x) {
                str[1].pop_back();
                inputTextY.setString(str[1]);
            }
            else
                vertscore.setPosition(inputFieldY.getPosition().x + inputTextY.getGlobalBounds().getSize().x - 7, inputFieldY.getPosition().y - 8);
            break;
        }
    }

    void drawVert() {
        if (timeCounter > 4000000)
        {
            timeCounter = 0;
            underscore_tick.restart();
        }
        if ((int)(underscore_tick.getElapsedTime().asMilliseconds() / 540) < timeCounter)
            window.draw(vertscore);
        else if ((int)(underscore_tick.getElapsedTime().asMilliseconds() / 540) > timeCounter)
            timeCounter += 2;
    }

public:
    Menu() = delete;
    Menu(sf::RenderWindow& Window, sf::VertexArray& controlBezier, sf::VertexArray& drawnBezier, sf::Font& font) :window(Window), bezierControlVerts(controlBezier), bezierDrawnVerts(drawnBezier),
        i1({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),
        j1({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),
        i2({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),
        j2({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),
        interval1({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),
        comboBox({ "Control points", "Curve points" }, { ((float)window.getSize().x / 3.f) / 5.f, 7 * ((float)window.getSize().y / 4.f) / 8.f }, font),
        interval2({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),
        steps({ (float)window.getSize().x / 24.f,  (float)window.getSize().y / 66.f }, 20, font),       
        listBox({ ((float)window.getSize().x / 3.f) / 2.1f, ((float)window.getSize().y / 4.f) / 1.1f }, { ((float)window.getSize().x / 3.f) / 2.f + (((float)window.getSize().x / 3.f) / 2.f - ((float)window.getSize().x / 3.f) / 2.1f) / 2.f, (((float)window.getSize().y / 4.f) - ((float)window.getSize().y / 4.f) / 1.1f) / 2.f }, 10, font)
    {

        CreateRoundedRectangle(menuRect, { 0,0 }, { (float)window.getSize().x / 3.f, (float)window.getSize().y / 4.f }, 0.33, 20);
        menuRect.setOutlineColor(sf::Color::Black);
        menuRect.setOutlineThickness(-2);
        sf::Vector2f menuSize = menuRect.getGlobalBounds().getSize();

        CreateRoundedRectangle(inputFieldX, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
        inputFieldX.setOutlineColor(sf::Color::Black);
        inputFieldX.setOutlineThickness(-2);
        sf::Vector2f inputFldSize = inputFieldX.getGlobalBounds().getSize();
        inputFieldX.setPosition({ 5 + ((menuSize.x / 4.f) - inputFldSize.x) / 2.f, ((menuSize.y / 2.f) - inputFldSize.y) / 2.f });
        inputTextX.setFont(font);
        inputTextX.setFillColor(sf::Color::Black);
        inputTextX.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
        inputTextX.setPosition(inputFieldX.getPosition());
        inputTextX.move({ 3,-5 });

        CreateRoundedRectangle(inputFieldY, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
        inputFieldY.setOutlineColor(sf::Color::Black);
        inputFieldY.setOutlineThickness(-2);
        inputFieldY.setPosition({ 5 + (menuSize.x / 4.f) + ((menuSize.x / 4.f) - inputFldSize.x) / 2.f, ((menuSize.y / 2.f) - inputFldSize.y) / 2.f });
        inputTextY.setFont(font);
        inputTextY.setFillColor(sf::Color::Black);
        inputTextY.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
        inputTextY.setPosition(inputFieldY.getPosition());
        inputTextY.move({ 3,-5 });

        CreateRoundedRectangle(changeButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
        changeButton.setOutlineColor(sf::Color::Black);
        changeButton.setOutlineThickness(-2);
        sf::Vector2f setBtnSize = changeButton.getGlobalBounds().getSize();
        changeButton.setPosition({ 7 + menuSize.x / 6.f + ((menuSize.x / 6.f) - setBtnSize.x) / 2.f,   menuSize.y / 3.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });
        changeText.setString("Change");
        changeText.setFillColor(sf::Color::Black);
        changeText.setFont(font);
        changeText.setCharacterSize(4 * std::min(setBtnSize.x, setBtnSize.y) / 5);
        changeText.setPosition(changeButton.getPosition() + sf::Vector2f({ (setBtnSize.x - changeText.getGlobalBounds().getSize().x) / 2.f, -4 }));

        CreateRoundedRectangle(addButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
        addButton.setOutlineColor(sf::Color::Black);
        addButton.setOutlineThickness(-2);
        addButton.setPosition({ 7 + ((menuSize.x / 6.f) - setBtnSize.x) / 2.f, menuSize.y / 3.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });
        addText.setString("Add");
        addText.setFillColor(sf::Color::Black);
        addText.setFont(font);
        addText.setCharacterSize(4 * std::min(setBtnSize.x, setBtnSize.y) / 5);
        addText.setPosition(addButton.getPosition() + sf::Vector2f({ (setBtnSize.x - addText.getGlobalBounds().getSize().x) / 2.f, -4 }));

        CreateRoundedRectangle(deleteButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
        deleteButton.setOutlineColor(sf::Color::Black);
        deleteButton.setOutlineThickness(-2);
        deleteButton.setPosition({ 7 + 2 * menuSize.x / 6.f + ((menuSize.x / 6.f) - setBtnSize.x) / 2.f, menuSize.y / 3.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });
        deleteText.setString("Delete");
        deleteText.setFillColor(sf::Color::Black);
        deleteText.setFont(font);
        deleteText.setCharacterSize(4 * std::min(setBtnSize.x, setBtnSize.y) / 5);
        deleteText.setPosition(deleteButton.getPosition() + sf::Vector2f({ (setBtnSize.x - deleteText.getGlobalBounds().getSize().x) / 2.f, -4 }));

        vertscore = sf::Text("|", font, std::min(inputFldSize.x, inputFldSize.y) - 5);
        vertscore.setFillColor(sf::Color::Black);
        underscore_tick.restart();

        radioButton = sf::CircleShape((float)std::min(menuRect.getGlobalBounds().getSize().x, menuRect.getGlobalBounds().getSize().y) / 22.f);
        radioButton.setOutlineColor(sf::Color::Black);
        radioButton.setOutlineThickness(-2);
        radioButton.setPosition({ ((float)menuRect.getGlobalBounds().getSize().x / 8.f - 2 * radioButton.getRadius()) / 2.f  -15, menuSize.y/1.8f});

                
        interval1.setPosititon(menuRect.getPosition() + sf::Vector2f({  + menuSize.x * 5.f / 24.f, 2 * menuSize.y / 3.f -33.f}));
        interval1.setNameString(L"Left border (t)");
        interval2.setPosititon(menuRect.getPosition() + sf::Vector2f({ 30 + menuSize.x / 3.f,  2 * menuSize.y / 3.f -33.f}));
        interval2.setNameString(L"Right border (t)");
        i1.setPosititon(menuRect.getPosition() + sf::Vector2f({  (menuSize.x / 4.f - i1.getSize().x)/2.f,  menuSize.y / 5.f}));
        i1.setNameString(L"i1");
        j1.setPosititon(menuRect.getPosition() + sf::Vector2f({ menuSize.x / 4.f + (menuSize.x / 4.f - j1.getSize().x) / 2.f,   menuSize.y / 5.f }));
        j1.setNameString(L"j1");
        i2.setPosititon(menuRect.getPosition() + sf::Vector2f({ (menuSize.x / 4.f - i2.getSize().x) / 2.f, 2 * menuSize.y / 5.f }));
        i2.setNameString(L"i2");
        j2.setPosititon(menuRect.getPosition() + sf::Vector2f({ menuSize.x / 4.f + (menuSize.x / 4.f - j2.getSize().x) / 2.f,  2 * menuSize.y / 5.f }));
        j2.setNameString(L"j2");
        steps.setPosititon((interval1.getPosition() + interval2.getPosition()) / 2.f + sf::Vector2f({ 0,steps.getSize().y  }));
        steps.setNameString(L"Number of steps");

        tmp = sf::Text("x", font, std::min(inputFieldX.getGlobalBounds().getSize().x, inputFieldX.getGlobalBounds().getSize().y) - 5);
        tmp.setFillColor(sf::Color::Black);

        CreateRoundedRectangle(buildButton, { 0,0 }, { menuSize.x / 6.5f,  menuSize.y / 8.4f }, 0.33, 20); //menuRect
        buildButton.setOutlineColor(sf::Color::Black);
        buildButton.setOutlineThickness(-2);
        buildButton.setPosition({ ((float)menuRect.getGlobalBounds().getSize().x / 9.f - 2 * radioButton.getRadius()) / 2.f, menuSize.y / 1.35f});
    }
    bool getMenuState() {
        return menuState;
    }

    std::vector < float > getParams() {
        wchar_t* end;
        if (!menuState)
            return { std::wcstof(interval1.getEditString().c_str(),&end), std::wcstof(interval2.getEditString().c_str(),&end),std::wcstof(steps.getEditString().c_str(),&end) };
        else
            return { std::wcstof(i1.getEditString().c_str(),&end),std::wcstof(j1.getEditString().c_str(),&end),std::wcstof(i2.getEditString().c_str(),&end),std::wcstof(j2.getEditString().c_str(),&end), (float)(listBox.getItemsCount() - listBox.getSelectedIndex() - 1)};
    }

    void retreiveControlVerts(sf::VertexArray& vertices) {
        bezierControlVerts = vertices;
    }

    void retreiveVerts(sf::VertexArray& vertices) {
        bezierDrawnVerts = vertices;
    }

    void scroll(int scroll) {
        if (scroll >= 0)
            listBox.scroll(1);
        else
            listBox.scroll(-1);
    }

    void updTable() {
        
        listBox.clear();
        if (!menuState) {
            for (int i = bezierControlVerts.getVertexCount(); i; i--)
                listBox.addItem("   #" + std::to_string(i) + "   x = " + std::to_string(bezierControlVerts[i - 1].position.x) + ";   y = " + std::to_string(bezierControlVerts[i - 1].position.y) + ";");
        }
        else
            for (int i = bezierDrawnVerts.getVertexCount(); i; i--)
                listBox.addItem("   #" + std::to_string(i) + "   x = " + std::to_string(bezierDrawnVerts[i - 1].position.x) + ";   y = " + std::to_string(bezierDrawnVerts[i - 1].position.y) + ";");
    }

    void move(sf::Vector2f diff) {
        menuRect.move(diff);
        changeButton.move(diff);
        addButton.move(diff);
        deleteButton.move(diff);
        inputFieldX.move(diff);
        inputFieldY.move(diff);
        listBox.move(diff);
        changeText.move(diff);
        addText.move(diff);
        deleteText.move(diff);
        inputTextX.move(diff);
        inputTextY.move(diff);
        radioButton.move(diff);
        interval1.move(diff);
        interval2.move(diff);
        steps.move(diff);
        comboBox.move(diff);
        i1.move(diff);
        i2.move(diff);
        j2.move(diff);
        j1.move(diff);
        buildButton.move(diff);
    }

    void draw(sf::Mouse mouse) {
        if (moving)
            move(((sf::Vector2f)mouse.getPosition() - menuRect.getPosition()) - moveDiff);

        window.draw(menuRect);
        listBox.draw(window);

        if (!menuState)
        {
            window.draw(changeButton);
            window.draw(addButton);
            window.draw(deleteButton);
            window.draw(inputFieldX);
            window.draw(inputFieldY);
            window.draw(changeText);
            window.draw(addText);
            window.draw(deleteText);
            window.draw(inputTextX);
            window.draw(inputTextY);
            tmp.setString("x");
            tmp.setPosition(inputFieldX.getPosition());
            tmp.move({ (inputFieldX.getGlobalBounds().getSize().x - tmp.getGlobalBounds().getSize().x) / 2.f, -40 });
            window.draw(tmp);
            tmp.setString("y");
            tmp.setPosition(inputFieldY.getPosition());
            tmp.move({ (inputFieldX.getGlobalBounds().getSize().x - tmp.getGlobalBounds().getSize().x) / 2.f,-47 });
            window.draw(tmp);
            interval1.draw(window);
            interval2.draw(window);
            steps.draw(window);
            //tmp.move({ (inputFieldX.getGlobalBounds().getSize().x - tmp.getGlobalBounds().getSize().x) / 2.f,-47 });
        }
        else
        {
            i1.draw(window);
            j1.draw(window);
            i2.draw(window);
            j2.draw(window);
        }

        window.draw(buildButton);
        tmp.setString("Apply");
        tmp.setPosition(buildButton.getPosition() + sf::Vector2f({ (buildButton.getGlobalBounds().getSize().x - tmp.getGlobalBounds().getSize().x) / 2.f,-7 }));
        window.draw(tmp);
        tmp.setString("Mesh");
        tmp.setScale(0.85, 0.85);
        tmp.setPosition(radioButton.getPosition() + sf::Vector2f({ radioButton.getRadius() * 2,  2 }));
        tmp.move({ 0,-7 });
        window.draw(tmp);
        tmp.setScale(1, 1);   
        window.draw(radioButton);
        comboBox.draw(window, mouse);

        if (show_mesh) {
            radioButton.setFillColor(sf::Color::Black);
            radioButton.move(radioButton.getGlobalBounds().getSize() / 2.f);
            radioButton.setScale(0.6, 0.6);
            radioButton.move(-radioButton.getGlobalBounds().getSize() / 2.f);
            window.draw(radioButton);
            radioButton.setFillColor(sf::Color::White);
            radioButton.move(radioButton.getGlobalBounds().getSize() / 2.f);
            radioButton.setScale(1, 1);
            radioButton.move(-radioButton.getGlobalBounds().getSize() / 2.f);
        }

        if (typingIndex != -1)
            drawVert();
    }

    int process(sf::Event& event) {
        int res = comboBox.handleEvent(event);
        if (res)
        {
            if (res == 1) 
            {
                menuState = !menuState;
                updTable();
                return 1;
            }
            
            return -1;
        }  
        else if (event.type == sf::Event::MouseButtonPressed)
        {
            if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, menuRect.getPosition(), menuRect.getGlobalBounds().getSize()))
            {   
                typingIndex = -1;
                
                if (!menuState)
                {
                    if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, changeButton.getPosition(), changeButton.getGlobalBounds().getSize()) ||
                        is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, addButton.getPosition(), addButton.getGlobalBounds().getSize()) ||
                        is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, deleteButton.getPosition(), deleteButton.getGlobalBounds().getSize()))
                    {


                        wchar_t* endptr;

                        if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, changeButton.getPosition(), changeButton.getGlobalBounds().getSize()))
                        {
                            if (!(str[0] != L"" && str[1] != L""))
                                return 3;

                            if (listBox.getSelectedIndex() == -1)
                                return 4;

                            if (listBox.getSelectedIndex())
                                bezierControlVerts[listBox.getItemsCount() - listBox.getSelectedIndex() - 1].position = { wcstof(str[0].c_str(), &endptr), wcstof(str[1].c_str(), &endptr) };
                            updTable();
                        }
                        else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, addButton.getPosition(), addButton.getGlobalBounds().getSize()))
                        {
                            if (!(str[0] != L"" && str[1] != L""))
                                return 3;

                            bezierControlVerts.append(sf::Vertex({ wcstof(str[0].c_str(), &endptr), wcstof(str[1].c_str(), &endptr) }, sf::Color::Red));
                            updTable();
                        }
                        else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, deleteButton.getPosition(), deleteButton.getGlobalBounds().getSize()))
                        {
                            if (listBox.getSelectedIndex() == -1)
                                return 4;

                            sf::VertexArray tmp = bezierControlVerts;
                            bezierControlVerts.clear();
                            for (int i = 0; i < tmp.getVertexCount(); i++)
                                if (i != listBox.getItemsCount() - listBox.getSelectedIndex() - 1)
                                    bezierControlVerts.append(tmp[i]);
                            updTable();
                        }
                        return 1;
                    }
                    else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, inputFieldX.getPosition(), inputFieldX.getGlobalBounds().getSize()))
                    {
                        vertscore.setPosition(inputFieldX.getPosition().x + inputTextX.getGlobalBounds().getSize().x - 6, inputFieldX.getPosition().y - 8);
                        typingIndex = 0;
                        return -1;
                    }
                    else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, inputFieldY.getPosition(), inputFieldY.getGlobalBounds().getSize()))
                    {
                        vertscore.setPosition(inputFieldY.getPosition().x + inputTextY.getGlobalBounds().getSize().x - 6, inputFieldY.getPosition().y - 8);
                        typingIndex = 1;
                        return -1;
                    }
                }
                else
                {

                }
                if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, buildButton.getPosition(), buildButton.getGlobalBounds().getSize()))
                {
                    if (!menuState)
                    {
                        if (interval1.getEditString() != L"" &&
                            interval2.getEditString() != L"" &&
                            steps.getEditString() != L"")
                        {
                            if (getParams()[0] >= getParams()[1])
                                return 6;
                            else if (getParams()[2] == 0)
                                return 7;

                            return 5;
                        }
                        else
                            return 3;
                    }
                    else
                    {

                        if (i1.getEditString() != L"" &&
                            j1.getEditString() != L"" &&
                            i2.getEditString() != L"" &&
                            j2.getEditString() != L"")
                        {
                            if (getParams()[0] > getParams()[2] ||
                                getParams()[1] > getParams()[3])
                                return 8;
                            else if (getParams()[0] < 0 || getParams()[0] > bezierControlVerts.getVertexCount() - 1 ||
                                getParams()[1] < 0 || getParams()[1] > bezierControlVerts.getVertexCount() - 1 ||
                                getParams()[2] < 0 || getParams()[2] > bezierControlVerts.getVertexCount() - 1 ||
                                getParams()[3] < 0 || getParams()[3] > bezierControlVerts.getVertexCount() - 1)
                                return 9;

                            else if (listBox.getSelectedIndex() == -1 || listBox.getItemsCount() - listBox.getSelectedIndex() - 1 < 0)
                                return 10;
                            else
                                return 11;
                        }
                    }
                }
                if (processEditTexts(event, menuState))
                {
                    return -1;
                }
                else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, listBox.getPosition(), listBox.getSize()))
                {
                    listBox.setSelectedIndex(listBox.clickedItemIndex({ (float)event.mouseButton.x, (float)event.mouseButton.y }));
                    return -1;
                }
                else if (VectorLen(sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }) - (radioButton.getPosition() + sf::Vector2f({ radioButton.getRadius(), radioButton.getRadius() }))) <= radioButton.getRadius())
                {
                    show_mesh = !show_mesh;
                    return -1;
                }
                else {
                    moveDiff = sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }) - menuRect.getPosition();
                    moving = 1;
                    return -1;
                }
            }
        }
        else if (event.type == sf::Event::MouseButtonReleased)
        {
            moving = 0;
        }
        else if (event.type == sf::Event::TextEntered) {
            if (processEditTexts(event, menuState))
                return -1;

            if (!menuState)
                keyEntered(event.text.unicode);
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == 73)
                listBox.scroll(-1);
            else if (event.key.code == 74)
                listBox.scroll(1);
            else if (event.key.code == sf::Keyboard::W)
                return -2;
            else if (event.key.code == sf::Keyboard::S)
                return -3;
        }

        return 0;
    }

    void clear() {
        str[0].clear();
        str[1].clear();

        inputTextX.setString("");
        inputTextY.setString("");

        interval1.clear();
        interval2.clear();
        steps.clear();
    }

    bool is_mesh() {
        return show_mesh;
    }
};


#endif