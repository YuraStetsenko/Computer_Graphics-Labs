#ifndef EDIT_TEXT_H_YURA
#define EDIT_TEXT_H_YURA

#include <set>
#include <string>
#include "func.hpp"

class EditText {
    friend class Menu;
private:
    sf::ConvexShape frame;
    sf::Font font;
    sf::Text nameText;
    sf::Text editText;
    sf::Text vertscore;
    bool typing = 0;

    static int timeCounter;
    static std::wstring str;
    static sf::Clock vertscore_tick;
    static EditText* current;
    static std::set<EditText*> All;
public:

    ~EditText() {
        All.erase(this);
    }
    EditText() = delete;
    EditText(sf::Vector2f size, int charSize, sf::Font &font) {
        vertscore_tick.restart();

        CreateRoundedRectangle(frame, { 0,0 }, size, 0.15, 20);
        frame.setOutlineColor(sf::Color::Black);
        frame.setOutlineThickness(-2);


        nameText.setFont(font);
        nameText.setFillColor(sf::Color::Black);
        nameText.setCharacterSize(charSize);
        nameText.setPosition( frame.getPosition() );
        nameText.setString(L"I");
        nameText.move({ 0 ,-frame.getGlobalBounds().getSize().y -5});
        //setNameString(L"1");
        editText.setFont(font);
        editText.setFillColor(sf::Color::Black);
        editText.setCharacterSize(charSize);
        editText.setPosition(frame.getPosition() + sf::Vector2f{ 3,-2 });

        vertscore.setString("|");
        vertscore.setFillColor(sf::Color::Black);
        vertscore.setCharacterSize(charSize-1);
        vertscore.setFont(font);

        All.insert(this);
    }

    void drawVert(sf::RenderWindow& window) {
        if (timeCounter > 4000000)
        {
            timeCounter = 0;
            vertscore_tick.restart();
        }
        if ((int)(vertscore_tick.getElapsedTime().asMilliseconds() / 540) < timeCounter)
            window.draw(vertscore);
        else if ((int)(vertscore_tick.getElapsedTime().asMilliseconds() / 540) > timeCounter)
            timeCounter += 2;
    }

    void move(sf::Vector2f pos) {
        setPosititon(getPosition() + pos);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(frame);
        window.draw(editText);
        window.draw(nameText);

        if (typing)
        {
            vertscore.setPosition(editText.getPosition().x + editText.getGlobalBounds().getSize().x -2, editText.getPosition().y - 2);
            drawVert(window);
        }
    }

    std::wstring getNameString() {
        return nameText.getString();
    }


    std::wstring getEditString() {
        return editText.getString();
    }

    void setNameString(std::wstring str) {
        nameText.setString(str);
        nameText.setPosition(getPosition() + sf::Vector2f({ (frame.getGlobalBounds().getSize().x - nameText.getGlobalBounds().getSize().x) / 2.f , 0}));
        //nameText.move({ (frame.getGlobalBounds().getSize().x - nameText.getGlobalBounds().getSize().x) / 2.f , 0.f });
    }

    sf::Vector2f getSize() {
        return sf::Vector2f({frame.getGlobalBounds().getSize().x, (frame.getPosition().y+ frame.getGlobalBounds().getSize().y) - nameText.getPosition().y});
    }
    sf::Vector2f getPosition() {
        return { frame.getPosition().x, nameText.getPosition().y };
    }

    void setEditString(std::wstring str) {
        editText.setString(str);
    }

    void setPosititon(sf::Vector2f pos) {

        frame.setPosition(pos.x, pos.y + frame.getGlobalBounds().getSize().y + 5);
        nameText.setPosition(pos.x, pos.y);
        setNameString(getNameString());
        editText.setPosition(frame.getPosition() + sf::Vector2f({3,-2}));
    }

    void setSize(sf::Vector2f size, int charSize) {
        sf::Vector2f tmp = frame.getPosition();

        CreateRoundedRectangle(frame, { 0,0 }, size, 0.15, 20);

        frame.setPosition(tmp);

        nameText.setCharacterSize(charSize);
        editText.setCharacterSize(charSize);
        vertscore.setCharacterSize(charSize - 2);
    }

    bool isMouseOver(sf::Vector2f mousePos) {
        if (frame.getGlobalBounds().contains(mousePos))
            return 1;

        return 0;
    }

    friend bool processEditTexts(sf::Event event/*, bool menuState*/)
    {

        if (event.type == sf::Event::MouseButtonPressed)
        {
            for (auto IT = EditText::All.begin(); IT != EditText::All.end(); IT++)
                if ((*IT)->isMouseOver({ (float)event.mouseButton.x,(float)event.mouseButton.y }))
                {
                    EditText::current = *IT;
                    EditText::current->typing = 1;
                    EditText::str = EditText::current->getEditString();
                    IT++;
                    while (IT != EditText::All.end())
                        (*IT++)->typing = 0;
                    
                    /*if (menuState &&
                        EditText::current->getNameString() != L"i1" &&
                        EditText::current->getNameString() != L"i2" &&
                        EditText::current->getNameString() != L"j1" &&
                        EditText::current->getNameString() != L"j2")
                    {
                        EditText::current->typing = 0;
                        EditText::current = NULL;
                        return 0;
                    }*/

                    return 1;
                }
                else (*IT)->typing = 0;

            EditText::current = NULL;
            return 0;
        }
        else if (EditText::current == NULL || event.type != sf::Event::TextEntered)
            return 0;



        if (event.text.unicode == '\b') {
            // Backspace
            if (!EditText::str.empty())
                EditText::str.pop_back();
        }
        else if (
            (event.text.unicode >= '0' && event.text.unicode <= '9' ||
                event.text.unicode == '-' && EditText::str.empty() ||
                event.text.unicode == '.' && !EditText::str.empty() && !std::wcschr((EditText::str.c_str()), '.')) &&
            !(event.text.unicode >= '0' && event.text.unicode <= '9' && EditText::str.size() == 1 && EditText::str[0] == '0' ||
                event.text.unicode >= '0' && event.text.unicode <= '9' && EditText::str.size() == 2 && EditText::str[0] == '-' && EditText::str[1] == '0' ||
                event.text.unicode == '.' && EditText::str.size() == 1 && EditText::str[0] == '-'))
        {
            if ((EditText::current->nameText.getString() == L"Time Taken" || EditText::current->nameText.getString() == L"Scale Factor") && event.text.unicode == '-')
                return 1;

            EditText::str += event.text.unicode;
        }
        EditText::current->setEditString(EditText::str);
        if (EditText::current->editText.getPosition().x + EditText::current->editText.getGlobalBounds().getSize().x >= EditText::current->getPosition().x + EditText::current->getSize().x)
        {
            EditText::str.pop_back();
            EditText::current->setEditString(EditText::str);
        }

        return 1;
    }

    void clear() {
        editText.setString("");
    }
};

bool processEditTexts(sf::Event event/*, bool menuStates*/);








#endif