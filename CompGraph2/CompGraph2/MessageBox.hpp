#ifndef MESSAGE_BOX_H_YURA
#define MESSAGE_BOX_H_YURA

#include <SFML/Graphics.hpp>
#include "func.hpp"

class MessageBox {
private:
    bool active = 0;
    bool moving_the_box = 0;
    sf::ConvexShape background;
    sf::ConvexShape okButton;
    sf::Text okText;
    sf::Text message;
    sf::Vector2f cursorDiff = { 0,0 };
    sf::RenderWindow& window;
    sf::Font font;

    void AdjustPositions(sf::Vector2f newPos) {
        sf::Vector2f diff = newPos - background.getPosition();
        background.setPosition(newPos);
        okButton.move(diff);
        okText.move(diff);
        message.move(diff);
    }
    void pseudoConstructor(std::wstring msg) {
        sf::Vector2f size = { window.getSize().x / 4.f,window.getSize().y / 9.f };
        sf::Vector2f position = { (window.getSize().x - size.x) / 2, (window.getSize().y - size.y) / 2 };

        CreateRoundedRectangle(background, { 0,0 }, size, 0.33, 15);
        background.setFillColor(sf::Color::White);
        background.setOutlineColor(sf::Color::Black);
        background.setOutlineThickness(-2);
        background.setPosition(position);

        sf::Vector2f OKsize = { size.x / 2,size.y / 5 };
        sf::Vector2f OKpos = { position.x + (size.x - OKsize.x) / 2, position.y + 3 * (size.y - OKsize.y) / 4 };
        CreateRoundedRectangle(okButton, { 0,0 }, OKsize, 0.33, 15);
        okButton.setOutlineColor(sf::Color::Black);
        okButton.setFillColor(sf::Color(128, 128, 128, 30));
        okButton.setOutlineThickness(-2);
        okButton.setPosition(OKpos);

        okText.setFont(font);
        okText.setFillColor(sf::Color::Black);
        okText.setCharacterSize(unsigned(size.y / 6));
        okText.setString("Ok");
        okText.setPosition(OKpos.x + (OKsize.x - okText.getGlobalBounds().getSize().x) / 2, OKpos.y + (OKsize.y - okText.getGlobalBounds().getSize().y) / 3 - 5);

        message.setFont(font);
        message.setFillColor(sf::Color::Black);
        message.setCharacterSize(unsigned(size.y / 6));
        message.setString(msg);
        message.setPosition(position.x + (size.x - message.getGlobalBounds().getSize().x) / 2, position.y + (size.y - message.getGlobalBounds().getSize().y) / 5);
    }
public:
    MessageBox() = delete;
    MessageBox(sf::RenderWindow& Window, std::wstring Message, sf::Font& fOnt):window(Window), font(fOnt) {
        sf::Vector2f size = { window.getSize().x / 4.f,window.getSize().y / 9.f };
        sf::Vector2f position = { (window.getSize().x - size.x) / 2, (window.getSize().y - size.y) / 2 };

        CreateRoundedRectangle(background, { 0,0 }, size, 0.33, 15);
        background.setFillColor(sf::Color::White);
        background.setOutlineColor(sf::Color::Black);
        background.setOutlineThickness(-2);
        background.setPosition(position);

        sf::Vector2f OKsize = { size.x / 2,size.y / 5 };
        sf::Vector2f OKpos = { position.x + (size.x - OKsize.x) / 2, position.y + 3 * (size.y - OKsize.y) / 4 };
        CreateRoundedRectangle(okButton, { 0,0 }, OKsize, 0.33, 15);
        okButton.setOutlineColor(sf::Color::Black);
        okButton.setFillColor(sf::Color(128, 128, 128, 30));
        okButton.setOutlineThickness(-2);
        okButton.setPosition(OKpos);

        okText.setFont(font);
        okText.setFillColor(sf::Color::Black);
        okText.setCharacterSize(unsigned(size.y / 6));
        okText.setString("Ok");
        okText.setPosition(OKpos.x + (OKsize.x - okText.getGlobalBounds().getSize().x) / 2, OKpos.y + (OKsize.y - okText.getGlobalBounds().getSize().y) / 3 - 5);

        message.setFont(font);
        message.setFillColor(sf::Color::Black);
        message.setCharacterSize(unsigned(size.y / 6));
        message.setString(Message);
        message.setPosition(position.x + (size.x - message.getGlobalBounds().getSize().x) / 2, position.y + (size.y - message.getGlobalBounds().getSize().y) / 5);
    }

    bool InteractionProc(sf::Event& action) {
        if (!active)
            return 0;

        if (action.type == sf::Event::MouseButtonPressed) {
            if (action.mouseButton.x >= background.getPosition().x && action.mouseButton.x <= background.getPosition().x + background.getGlobalBounds().getSize().x &&
                action.mouseButton.y >= background.getPosition().y && action.mouseButton.y <= background.getPosition().y + background.getGlobalBounds().getSize().y)
            {
                if (action.mouseButton.x >= okButton.getPosition().x && action.mouseButton.x <= okButton.getPosition().x + okButton.getGlobalBounds().getSize().x &&
                    action.mouseButton.y >= okButton.getPosition().y && action.mouseButton.y <= okButton.getPosition().y + okButton.getGlobalBounds().getSize().y)
                {
                    active = !active;
                    return 1;
                }
                else
                {
                    cursorDiff = { action.mouseButton.x - background.getPosition().x, action.mouseButton.y - background.getPosition().y };
                    moving_the_box = 1;
                    return 1;
                }
            }
        }
        else if (action.type == sf::Event::MouseButtonReleased)
        {
            moving_the_box = 0;
            return 1;
        }
    }
    void draw(sf::Mouse& mouse) {
        if (active) {
            if (moving_the_box) 
                AdjustPositions((sf::Vector2f)mouse.getPosition() - cursorDiff);

            window.draw(background);
            window.draw(okButton);
            window.draw(okText);
            window.draw(message);
        }
    }
    void Call() {
        active = !active;
    }
    void setString(std::wstring msg) {
        message.setString(msg);
        message.setPosition({ background.getPosition().x + (background.getGlobalBounds().getSize().x - message.getGlobalBounds().getSize().x) / 2.f, (background.getPosition().y + (background.getGlobalBounds().getSize().y / 2.f - message.getGlobalBounds().getSize().y) / 2.f) });
        if (!(background.getGlobalBounds().contains(message.getPosition()) && background.getGlobalBounds().contains(message.getPosition() + message.getGlobalBounds().getSize()))) {
            CreateRoundedRectangle(background, { 0,0 },  1.1f*message.getGlobalBounds().getSize() + sf::Vector2f({ 10,60 }), 0.33, 20);
            background.setPosition(message.getPosition());
            message.setPosition(background.getPosition().x + (background.getGlobalBounds().getSize().x - message.getGlobalBounds().getSize().x) / 2, background.getPosition().y + (background.getGlobalBounds().getSize().y - message.getGlobalBounds().getSize().y) / 5.f);
            okButton.setPosition(message.getPosition() + sf::Vector2f({ (message.getGlobalBounds().getSize().x - okButton.getGlobalBounds().getSize().x) / 2.f, message.getGlobalBounds().getSize().y+5 }));
            okText.setPosition(okButton.getPosition() + sf::Vector2f({ (okButton.getGlobalBounds().getSize().x - okText.getGlobalBounds().getSize().x) / 2.f, 0 }));
        }
        else
        {
            pseudoConstructor(msg);
        }
    }

};


#endif