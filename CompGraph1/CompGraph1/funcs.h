#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <string>

constexpr float pi = 3.14159265358979323846;
//curvature must be a number from 0 to 1, where 0 is a plain rectangle and 1 is an oval.
void CreateRoundedRectangle(sf::ConvexShape& RoundedRect, sf::Vector2f Position, sf::Vector2f Size, float curvature, unsigned pointsPerRoundSide);

bool loadFont(sf::Font &font);

//The coordinates must be in the order of connecting them
sf::ConvexShape CreateShapeByCoordinates(std::vector<sf::Vector2f> coordinates);

float VectorLen(sf::Vector2f vec);

float cos_triangle(float A, float B, float C);

float TrAngleCos(sf::Vector2f vecA, sf::Vector2f vecB, sf::Vector2f vecC);

//returns 1 if points are valid, 0 if not.
bool getLinesVectors(sf::Vector2f n[6], sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, sf::Vector2f D);

bool is_parallelogram(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, sf::Vector2f D, int& i, int& j);

sf::Vector2f LastParallelogramPoint(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, short option);

std::vector<sf::Vector2f> getOrderedPoints_parallelogram(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, short option);

bool CreateParallelogram(sf::ConvexShape& shape, sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, short option);

class MessageBox {
private:
    bool active = 0;
    bool moving_the_box = 0;
    sf::Vector2f size;
    sf::Vector2f position = { 0,0 };
    sf::ConvexShape background;
    sf::ConvexShape okButton;
    sf::Text okText;
    sf::Text message;
    sf::Vector2f OKsize;
    sf::Vector2f OKpos;
    sf::Vector2f MSGsize;
    sf::Vector2f MSGpos;
    sf::Vector2f cursorDiff = { 0,0 };
    void AdjustPositions(sf::Vector2f newPos) {
        sf::Vector2f diff = newPos - position;
        position = newPos;
        OKpos += diff;
        MSGpos += diff;
        background.setPosition(newPos);
        okButton.move(diff);
        okText.move(diff);
        message.move(diff);
    }
public:
    MessageBox() = delete;
    MessageBox(sf::RenderWindow* window, std::wstring Message, sf::Font* font) {
        size = { window->getSize().x / 4.f,window->getSize().y / 9.f };
        position = { (window->getSize().x - size.x) / 2, (window->getSize().y - size.y) / 2 };

        CreateRoundedRectangle(background, { 0,0 }, size, 0.33, 15);
        background.setFillColor(sf::Color::White);
        background.setOutlineColor(sf::Color::Black);
        background.setOutlineThickness(-2);
        background.setPosition(position);

        OKsize = { size.x / 2,size.y / 5 };
        OKpos = { position.x + (size.x - OKsize.x) / 2, position.y + 3 * (size.y - OKsize.y) / 4 };
        CreateRoundedRectangle(okButton, { 0,0 }, OKsize, 0.33, 15);
        okButton.setOutlineColor(sf::Color::Black);
        okButton.setFillColor(sf::Color(128, 128, 128, 30));
        okButton.setOutlineThickness(-2);
        okButton.setPosition(OKpos);

        okText.setFont(*font);
        okText.setFillColor(sf::Color::Black);
        okText.setCharacterSize(unsigned(size.y / 6));
        okText.setString("Ok");
        okText.setPosition(OKpos.x + (OKsize.x - okText.getGlobalBounds().getSize().x) / 2, OKpos.y + (OKsize.y - okText.getGlobalBounds().getSize().y) / 3 - 5);

        message.setFont(*font);
        message.setFillColor(sf::Color::Black);
        message.setCharacterSize(unsigned(size.y / 6));
        message.setString(Message);
        message.setPosition(position.x + (size.x - message.getGlobalBounds().getSize().x) / 2, position.y + (size.y - message.getGlobalBounds().getSize().y) / 5);
    }
    bool InteractionProc(sf::Event &action) {
        if (!active)
            return 0;

        if (action.type == sf::Event::MouseButtonPressed) {
            if (action.mouseButton.x >= position.x && action.mouseButton.x <= position.x + size.x &&
                action.mouseButton.y >= position.y && action.mouseButton.y <= position.y + size.y)
            {
                if (action.mouseButton.x >= OKpos.x && action.mouseButton.x <= OKpos.x + OKsize.x &&
                    action.mouseButton.y >= OKpos.y && action.mouseButton.y <= OKpos.y + OKsize.y)
                {
                    active = !active;
                    return 1;
                }
                else
                {
                    cursorDiff = { action.mouseButton.x - position.x, action.mouseButton.y - position.y };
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
    void draw(sf::RenderWindow* window, sf::Mouse &mouse) {
        if (active) {
            if (moving_the_box) {
                AdjustPositions((sf::Vector2f)mouse.getPosition() - cursorDiff);
            }

            window->draw(background);
            window->draw(okButton);
            window->draw(okText);
            window->draw(message);
        }
    }
    void Call() {
        active = !active;
    }
    void setString(std::wstring msg) {
        message.setString(msg);
        message.setPosition({ position.x + (size.x - message.getGlobalBounds().getSize().x) / 2.f, (position.y + (size.y/2.f - message.getGlobalBounds().getSize().y) / 2.f) });
    }
};

class Axis {
private:
    sf::VertexArray x_axis;
    sf::VertexArray y_axis;
    sf::VertexArray bufferShape;
    sf::Text bufferText;

    sf::Vector2f axis_centre_pos;
    sf::Vector2f centres_diff;
    sf::Vector2f mouse_diff;

    bool moving_the_axis = 0;
    float M = 30;

public:
    const float min_M = 10;
    const float max_M = 20000;
    float getM()const { return M; }
    sf::Vector2f getCentre()const { return axis_centre_pos + sf::Vector2f({ 0 ,0 }); }

    Axis() = delete;
    Axis(sf::RenderWindow* window, sf::Font& font) {
        axis_centre_pos = { ((float)window->getSize().x - 1.f) / 2.f, ((float)window->getSize().y - 1.f) / 2.f };
        x_axis.append(sf::Vertex({ 0,(float)window->getSize().y / 2 }, sf::Color::Black));
        x_axis.append(sf::Vertex({ (float)window->getSize().x,(float)window->getSize().y / 2 }, sf::Color::Black));
        x_axis.setPrimitiveType(sf::LinesStrip);
        y_axis.append(sf::Vertex({ (float)window->getSize().x / 2, 0 }, sf::Color::Black));
        y_axis.append(sf::Vertex({ (float)window->getSize().x / 2,(float)window->getSize().y }, sf::Color::Black));
        y_axis.setPrimitiveType(sf::LinesStrip);

        bufferShape.setPrimitiveType(sf::LinesStrip);
        bufferShape.append(sf::Vertex({ 0,0 }, sf::Color::Black));
        bufferShape.append(sf::Vertex({ 0,0 }, sf::Color::Black));
        bufferText.setFillColor(sf::Color::Black);
        bufferText.setFont(font);
    }


    void draw(sf::RenderWindow* window, sf::Mouse& mouse, bool show_mesh) {      
        if (axis_centre_pos.y > -(bufferText.getGlobalBounds().getSize().y + 2) && axis_centre_pos.y < window->getSize().y)
            window->draw(x_axis);
        if (axis_centre_pos.x > -(bufferText.getGlobalBounds().getSize().x + 2) && axis_centre_pos.x < window->getSize().x)
            window->draw(y_axis);
        x_axis[0].position += { 0, 1 };
        x_axis[1].position += { 0, 1 };
        y_axis[0].position += { 1, 0 };
        y_axis[1].position += { 1, 0 };
        if (axis_centre_pos.y > -(bufferText.getGlobalBounds().getSize().y + 2) && axis_centre_pos.y < window->getSize().y)
            window->draw(x_axis);
        if (axis_centre_pos.x > -(bufferText.getGlobalBounds().getSize().x + 2) && axis_centre_pos.x < window->getSize().x)
            window->draw(y_axis);
        x_axis[0].position += { 0, -2 };
        x_axis[1].position += { 0, -2 };
        y_axis[0].position += { -2, 0 };
        y_axis[1].position += { -2, 0 };
        if (axis_centre_pos.y > -(bufferText.getGlobalBounds().getSize().y + 2) && axis_centre_pos.y < window->getSize().y)
            window->draw(x_axis);
        if (axis_centre_pos.x > -(bufferText.getGlobalBounds().getSize().x + 2) && axis_centre_pos.x < window->getSize().x)
            window->draw(y_axis);
        x_axis[0].position += { 0, 1 };
        x_axis[1].position += { 0, 1 };
        y_axis[0].position += { 1, 0 };
        y_axis[1].position += { 1, 0 };

        //bufferShape.setSize({ 16, 1 });
        bufferText.setCharacterSize((int)(M / 2.0));
        bufferText.setFillColor(sf::Color::Black);
        bufferText.setString(std::to_string(1));
        int i = -1;
        for (float max = window->getSize().y, midX = axis_centre_pos.x, y = axis_centre_pos.y + M; y <= max; y += M, i--)
        {
            if (y < 0 || y > window->getSize().y)
                continue;

            if (show_mesh) {
                bufferShape[0].position = sf::Vector2f({ 0, (float)y });
                bufferShape[1].position = sf::Vector2f({ (float)window->getSize().x, (float)y });
            }
            else {
                bufferShape[0].position = sf::Vector2f({ (float)(midX - 8), (float)y });
                bufferShape[1].position = sf::Vector2f({ (float)(midX + 8), (float)y });
            }
            bufferText.setString(std::to_string(i));
            bufferText.setPosition({ (float)(midX + 7), (float)(y - bufferText.getGlobalBounds().getSize().y + 12) });
            window->draw(bufferText);
            window->draw(bufferShape);
        }
        i = 1;
        for (float midX = axis_centre_pos.x, y = axis_centre_pos.y - M; y >= 0; y -= M, i++)
        {
            if (y < 0 || y > window->getSize().y)
                continue;

            if (show_mesh) {
                bufferShape[0].position = sf::Vector2f({ 0, (float)y });
                bufferShape[1].position = sf::Vector2f({ (float)window->getSize().x, (float)y });
            }
            else {
                bufferShape[0].position = sf::Vector2f({ (float)(midX - 8), (float)y });
                bufferShape[1].position = sf::Vector2f({ (float)(midX + 8), (float)y });
            }
            bufferText.setString(std::to_string(i));
            bufferText.setPosition({ (float)(midX + 7), (float)(y - bufferText.getGlobalBounds().getSize().y + 12) });
            window->draw(bufferText);
            window->draw(bufferShape);
        }

        bufferText.setPosition({ axis_centre_pos.x - 60, 5 });
        bufferText.setString("y");
        bufferText.setCharacterSize(55);
        window->draw(bufferText);

        bufferText.setCharacterSize((int)(M / 2.0));
        bufferText.setString(std::to_string(1));

        float x = axis_centre_pos.x, midY = axis_centre_pos.y;
        i = 1;
        for (int max = window->getSize().x; x <= max; x += M, i++)
        {
            if (x < 0 || x > window->getSize().x)
                continue;

            if (show_mesh) {
                bufferShape[0].position = sf::Vector2f({ x, 0 });
                bufferShape[1].position = sf::Vector2f({ x, (float)window->getSize().x });
            }
            else {
                bufferShape[0].position = sf::Vector2f({ x, midY - 8 });
                bufferShape[1].position = sf::Vector2f({ x, midY + 8 });
            }
            bufferText.setPosition({ x + 2, (float)(midY + 2) });
            bufferText.setString(std::to_string(i));
            window->draw(bufferText);
            window->draw(bufferShape);
        }
        x = axis_centre_pos.x - M;
        i = -1;
        for (; x >= 0; x -= M, i--)
        {
            if (x < 0 || x > window->getSize().x)
                continue;

            if (show_mesh) {
                bufferShape[0].position = sf::Vector2f({ x, 0 });
                bufferShape[1].position = sf::Vector2f({ x, (float)window->getSize().x });
            }
            else {
                bufferShape[0].position = sf::Vector2f({ x, midY - 8 });
                bufferShape[1].position = sf::Vector2f({ x, midY + 8 });
            }
            bufferText.setPosition({ x + 2, midY + 2 });
            bufferText.setString(std::to_string(i));
            window->draw(bufferText);
            window->draw(bufferShape);
        }


        bufferText.setPosition({ (float)(window->getSize().x - 75), axis_centre_pos.y - 100 });
        bufferText.setString("x");
        bufferText.setCharacterSize(65);
        window->draw(bufferText);

    }


    bool proc(sf::RenderWindow& window, sf::Event& event) {
        if (moving_the_axis)
        {
            axis_centre_pos = (sf::Vector2f)sf::Mouse().getPosition() - mouse_diff;
            x_axis[0].position = sf::Vector2f({ 0, axis_centre_pos.y });
            x_axis[1].position = sf::Vector2f({ (float)window.getSize().x, axis_centre_pos.y });
            y_axis[0].position = sf::Vector2f({ axis_centre_pos.x, 0 });
            y_axis[1].position = sf::Vector2f({ axis_centre_pos.x,(float)window.getSize().y });
        }
        if (event.type == sf::Event::MouseButtonPressed) {
            //std::cout << event.mouseButton.x << ", " << event.mouseButton.y << "\n";
            mouse_diff = { (float)event.mouseButton.x, (float)event.mouseButton.y };
            mouse_diff -= axis_centre_pos;
            moving_the_axis = 1;
            return 1;
        }
        else if (event.type == sf::Event::MouseButtonReleased) {
            moving_the_axis = 0;
            return 1;
        }
        else if (event.type == sf::Event::MouseWheelScrolled) {

            centres_diff = { (float)event.mouseWheelScroll.x, (float)event.mouseWheelScroll.y };
            centres_diff -= axis_centre_pos;
            centres_diff /= M;

            if (event.mouseWheelScroll.delta < 0) {
                if (M > min_M)
                    M /= 1.1;
            }
            else
                if (M < max_M)
                    M *= 1.1;

            axis_centre_pos = sf::Vector2f({ (float)event.mouseWheelScroll.x, (float)event.mouseWheelScroll.y }) - M * centres_diff;
            x_axis[0].position = sf::Vector2f({ 0, axis_centre_pos.y });
            x_axis[1].position = sf::Vector2f({ (float)window.getSize().x, axis_centre_pos.y });
            y_axis[0].position = sf::Vector2f({ axis_centre_pos.x, 0 });
            y_axis[1].position = sf::Vector2f({ axis_centre_pos.x,(float)window.getSize().y });

            return 2;
        }

        return 0;
    }
};

class GradientRect : public sf::Drawable {
private:
    float width;
    float height;
    sf::Image gradientImage;
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Color clickedColor = sf::Color::White;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
        target.draw(sprite, states);
    }

    void generateGradient() {
        gradientImage.create(width, height);

        float step_y = 256 / height, step_x = 256 / width, step_z = 256 / (width + height);//VectorLen({ (float)width, (float)height });
        for (unsigned y = 0; y < height; y++)
            for (unsigned x = 0; x < width; x++)
                gradientImage.setPixel(x, y, sf::Color(255 - x * step_x, 255 - y * step_y, step_z * (x + y))); //VectorLen({(float)x,(float)y})));
    }

    sf::Color getColorAt(sf::Vector2f pos) {
        if (sprite.getGlobalBounds().contains(pos))
            return gradientImage.getPixel(static_cast<unsigned int>(pos.x - sprite.getPosition().x), static_cast<unsigned int>(pos.y - sprite.getPosition().y));
        
        return sf::Color::White; 
    }
public:
    GradientRect(float width, float height)
        : width(width), height(height) {
        generateGradient();
        texture.loadFromImage(gradientImage);
        sprite.setTexture(texture);
    }
    GradientRect(sf::Vector2f size)
        : width(size.x), height(size.y) {
        generateGradient();
        texture.loadFromImage(gradientImage);
        sprite.setTexture(texture);
    }

    void setPosition(sf::Vector2f pos) {
        sprite.setPosition(pos);
    }

    void move(sf::Vector2f offset) {
        sprite.move(offset);
    }
    

    bool handleClick(sf::Vector2f mousePos) {
        if (sprite.getGlobalBounds().contains(mousePos)) {
            clickedColor = getColorAt(mousePos);
            return true;
        }
        clickedColor = sf::Color::White;
        return false;
    }

    sf::Color getClickedColor() const {
        return clickedColor;
    }
};

sf::ConvexShape CreateTriangle(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c);

class ClickButton : public sf::Drawable {
private:
    sf::ConvexShape button;
    sf::Text buttonText;

public:
    ClickButton( sf::Vector2f position,  sf::Vector2f size,  std::string text,  sf::Font& font) {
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
        rect.move(rectBounds.width , rectBounds.height );
        rect.setScale(1.1, 1.2);
        ok.move({ rect.getPosition().x - ok.getGlobalBounds().getSize().x / 2.f , rect.getPosition().y + rect.getGlobalBounds().getSize().y / 2.f - 1.325f* ok.getGlobalBounds().getSize().y });

        rect.setOutlineColor(sf::Color::Black);
        rect.setOutlineThickness(-5);
    }

    void move(sf::Vector2f offset){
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
            return 0;
        }

        if (active)
        {
            if (ok.process(mousePos))
                call();
            else if (grad.handleClick(mousePos));
            else 
            {
                mouseDiff = mousePos - rect.getPosition();
                moving = 1;
            }

            return 1;
        }  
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

class Menu {
private:
    sf::RenderWindow& window;
    sf::ConvexShape menuRect;
    sf::ConvexShape setButton;
    sf::ConvexShape inputFieldX;
    sf::ConvexShape inputFieldY;
    sf::ConvexShape inputFieldLen;
    sf::CircleShape circle;
    sf::CircleShape radioButton;
    sf::CircleShape radioButton2;

    //ClickButton colorButton;

    float radius;
    float angle = 0;
    sf::VertexArray inclineLine;
    sf::Text setText;
    sf::Text inputTextX;
    sf::Text inputTextY;
    sf::Text inputTextLen;
    std::wstring str[3];
    sf::Font font;
    ClickButton colorButton;
    int typingIndex = -1;
    int make_square = -1;
    bool show_mesh = 0;
    bool moving = 0;
    bool rotating = 0;
    sf::Vector2f moveDiff;
    sf::Text vertscore;
    sf::Clock underscore_tick;
    int timeCounter = 0;

    void circleClicked(sf::Vector2f mouse) {
        sf::Vector2f vec = mouse - inclineLine[0].position;
        float A = VectorLen(vec);
        if (!A)
            return;
        //B == radius
        vec = mouse - (circle.getPosition() + (sf::Vector2f({ 2 * radius,radius })) );
        float C = VectorLen(vec);

        angle = acos(cos_triangle(A, radius, C));
        
        if (angle == 0)
            inclineLine[1].position = inclineLine[0].position+ sf::Vector2f{ radius, 0};
        else if (mouse.y >= circle.getPosition().y + radius) {
            angle = acos(cos_triangle(A, radius, C));
            inclineLine[1].position = inclineLine[0].position + sf::Vector2f{ radius * cos(angle), radius * sin(angle) };
        }
        else {
            angle = -acos(cos_triangle(A, radius, C));
            inclineLine[1].position = inclineLine[0].position + sf::Vector2f{ radius * cos(angle), radius * sin(angle) };
        }

    }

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
                vertscore.setPosition( inputFieldX.getPosition().x + inputTextX.getGlobalBounds().getSize().x - 7, inputFieldX.getPosition().y - 8);
            break;
        case 1:
            inputTextY.setString(str[1]);
            if (inputTextY.getGlobalBounds().getSize().x > inputFieldY.getGlobalBounds().getSize().x) {
                str[1].pop_back();
                inputTextY.setString(str[2]);
            }
            else
                vertscore.setPosition( inputFieldY.getPosition().x + inputTextY.getGlobalBounds().getSize().x - 7, inputFieldY.getPosition().y - 8);
            break;
        case 2:
            inputTextLen.setString(str[2]);
            if (inputTextLen.getGlobalBounds().getSize().x > inputFieldLen.getGlobalBounds().getSize().x) {
                str[2].pop_back();
                inputTextLen.setString(str[2]);
            }
            else
                vertscore.setPosition( inputFieldLen.getPosition().x + inputTextLen.getGlobalBounds().getSize().x - 7, inputFieldLen.getPosition().y - 8);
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
    float getLength()
    {
        wchar_t* end;
        if (inputTextLen.getString() != L"" && std::wcstof(str[2].c_str(), &end) > 0)
            return std::wcstof(str[2].c_str(), &end);
         
        return -1;
    }
    float getAngle(){
        return angle;
    }
    int is_square() {
        return make_square;
    }
    Menu() = delete;
    Menu(sf::RenderWindow& Window, sf::Font& fOnt) :window(Window), font(fOnt), colorButton({ 0,0 }, {100,40},"Colors",font) { //, colorButton({ 0,0 }, { 8*(float)std::min(menuRect.getGlobalBounds().getSize().x, menuRect.getGlobalBounds().getSize().y) / 12.6f,2*(float)std::min(menuRect.getGlobalBounds().getSize().x, menuRect.getGlobalBounds().getSize().y) / 12.6f },"Color",fOnt) {

        CreateRoundedRectangle(menuRect, { 0,0 }, (sf::Vector2f)window.getSize()/4.f, 0.33, 20);
        menuRect.setOutlineColor(sf::Color::Black);
        menuRect.setOutlineThickness(-2);
        sf::Vector2f menuSize = menuRect.getGlobalBounds().getSize();
        
       

        CreateRoundedRectangle(inputFieldX, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
        inputFieldX.setOutlineColor(sf::Color::Black);
        inputFieldX.setOutlineThickness(-2);
        sf::Vector2f inputFldSize = inputFieldX.getGlobalBounds().getSize();
        inputFieldX.setPosition({ 5+((menuSize.x / 4.f) - inputFldSize.x) / 2.f, ((menuSize.y / 2.f) - inputFldSize.y) / 2.f });

        CreateRoundedRectangle(inputFieldY, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
        inputFieldY.setOutlineColor(sf::Color::Black);
        inputFieldY.setOutlineThickness(-2);
        inputFieldY.setPosition({ 5+(menuSize.x / 4.f) + ((menuSize.x / 4.f) - inputFldSize.x) / 2.f, ((menuSize.y / 2.f) - inputFldSize.y) / 2.f });

        CreateRoundedRectangle(inputFieldLen, { 0,0 }, { menuSize.x / 4.2f,  menuSize.y / 8.4f }, 0.15, 20);
        inputFieldLen.setOutlineColor(sf::Color::Black);
        inputFieldLen.setOutlineThickness(-2);
        inputFieldLen.setPosition({5+ ((menuSize.x / 2.f) - inputFldSize.x) / 2.f, 7+inputFldSize.y +((menuSize.y / 2.f) - inputFldSize.y) / 2.f });

        CreateRoundedRectangle(setButton, { 0,0 }, { menuSize.x / 4.1f,  menuSize.y / 8.4f }, 0.15, 20); //menuRect
        setButton.setOutlineColor(sf::Color::Black);
        setButton.setOutlineThickness(-2);
        sf::Vector2f setBtnSize = setButton.getGlobalBounds().getSize();
        setButton.setPosition({ ((menuSize.x / 2.f) - setBtnSize.x) / 2.f, 3*menuSize.y / 4.f + ((menuSize.y / 4.f) - setBtnSize.y) / 2.f });

        radius = (menuRect.getGlobalBounds().getSize().x/ 4.1f < menuRect.getGlobalBounds().getSize().y)?(menuRect.getGlobalBounds().getSize().x / 4.1f):(menuRect.getGlobalBounds().getSize().y / 2.1f);
        circle = sf::CircleShape(radius,100);
        circle.setOutlineColor(sf::Color::Black);
        circle.setOutlineThickness(-2);
        circle.setPosition({ (menuSize.x / 2.f) + ((menuSize.x / 2.f) - 2 * radius) / 2.f, (menuSize.y - 2 * radius) / 2.f });

        inclineLine.setPrimitiveType(sf::LinesStrip);
        inclineLine.append(sf::Vertex(circle.getPosition() + sf::Vector2f({ radius, radius }), sf::Color::Black));
        inclineLine.append(sf::Vertex(circle.getPosition() + sf::Vector2f({ radius, 0 }), sf::Color::Black));

        setText.setString("Set");
        setText.setFillColor(sf::Color::Black);
        setText.setFont(font);
        setText.setCharacterSize(std::min(setBtnSize.x, setBtnSize.y));
        setText.setPosition(setButton.getPosition() + sf::Vector2f({(setBtnSize.x-setText.getGlobalBounds().getSize().x)/2.f,-7}));

        inputTextX.setFont(font);
        inputTextX.setFillColor(sf::Color::Black);
        inputTextX.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
        inputTextX.setPosition(inputFieldX.getPosition());
        inputTextX.move({ 3,-5 });
        
        inputTextY.setFont(font);
        inputTextY.setFillColor(sf::Color::Black);
        inputTextY.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
        inputTextY.setPosition(inputFieldY.getPosition());
        inputTextY.move({ 3,-5 });
        
        inputTextLen.setFont(font);
        inputTextLen.setFillColor(sf::Color::Black);
        inputTextLen.setCharacterSize(std::min(inputFldSize.x, inputFldSize.y) - 5);
        inputTextLen.setPosition(inputFieldLen.getPosition());
        inputTextLen.move({ 3,-5 });

        vertscore = sf::Text("|", font, std::min(inputFldSize.x, inputFldSize.y) - 5);
        vertscore.setFillColor(sf::Color::Black);
        underscore_tick.restart();

        radioButton = sf::CircleShape((float)std::min(menuRect.getGlobalBounds().getSize().x, menuRect.getGlobalBounds().getSize().y) / 12.6f);
        radioButton.setOutlineColor(sf::Color::Black);
        radioButton.setOutlineThickness(-2);
        radioButton.setPosition({ ((float)menuRect.getGlobalBounds().getSize().x / 2.f - 2 * radioButton.getRadius()) / 2.f, 7*(float)menuRect.getGlobalBounds().getSize().y / 12.f + ((float)menuRect.getGlobalBounds().getSize().y / 5.f - 2 * radioButton.getRadius()) / 2.f });
        radioButton.move({ -3.f * radioButton.getRadius(),0 });

        radioButton2 = sf::CircleShape((float)std::min(menuRect.getGlobalBounds().getSize().x, menuRect.getGlobalBounds().getSize().y) / 12.6f); 
        radioButton2.setOutlineColor(sf::Color::Black);
        radioButton2.setOutlineThickness(-2);
        radioButton2.setPosition({ ((float)menuRect.getGlobalBounds().getSize().x / 2.f - 2 * radioButton2.getRadius()) / 2.f, 7*(float)menuRect.getGlobalBounds().getSize().y / 12.f + ((float)menuRect.getGlobalBounds().getSize().y / 5.f - 2 * radioButton2.getRadius()) / 2.f });
        radioButton2.move({ 3.f * radioButton2.getRadius(),0 });

        //colorButton.setOrigin(colorButton.getGlobalBounds().getSize() / 2.f);
        colorButton.move({ -0.75f*radioButton2.getRadius() +((float)menuRect.getGlobalBounds().getSize().x / 2.f - 2 * radioButton2.getRadius()) / 2.f, 7 * (float)menuRect.getGlobalBounds().getSize().y / 12.f + ((float)menuRect.getGlobalBounds().getSize().y / 5.f - 2 * radioButton2.getRadius()) / 2.f + 7 });
    }

    void move(sf::Vector2f diff) {
        menuRect.move(diff);
        setButton.move(diff);
        inputFieldX.move(diff);
        inputFieldY.move(diff);
        inputFieldLen.move(diff);
        circle.move(diff);
        inclineLine[0].position += diff;
        inclineLine[1].position += diff;
        setText.move(diff);
        inputTextX.move(diff);
        inputTextY.move(diff);
        inputTextLen.move(diff);
        radioButton.move(diff);
        radioButton2.move(diff);
        colorButton.move(diff);
    }

    void draw(sf::Mouse mouse) {
        if (rotating)
            //if (inputStrX != "" && inputStrY != "") 
            circleClicked((sf::Vector2f)mouse.getPosition());
        if (moving)
            move(((sf::Vector2f)mouse.getPosition() - menuRect.getPosition()) - moveDiff);
        
        sf::Text tmp("x", font, std::min(inputFieldX.getGlobalBounds().getSize().x, inputFieldX.getGlobalBounds().getSize().y) - 5);
        tmp.setFillColor(sf::Color::Black);

        window.draw(menuRect);
        window.draw(setButton);
        window.draw(inputFieldX);
        tmp.setPosition(inputFieldX.getPosition());
        tmp.move({ 70,-40 });
        window.draw(tmp);
        window.draw(inputFieldY);
        tmp.setString("y");
        tmp.setPosition(inputFieldY.getPosition());
        tmp.move({ 70,-47 });
        window.draw(tmp);
        window.draw(inputFieldLen);
        tmp.setString("length");
        tmp.setPosition(inputFieldLen.getPosition());
        tmp.move({ 25,35 });
        window.draw(tmp);
        window.draw(circle);
        window.draw(inclineLine);
        window.draw(setText);
        window.draw(inputTextX);
        window.draw(inputTextY);
        window.draw(inputTextLen);
        window.draw(radioButton);
        window.draw(radioButton2);
        window.draw(colorButton);
        if (show_mesh){
            radioButton.setFillColor(sf::Color::Black);
            radioButton.move( radioButton.getGlobalBounds().getSize() / 2.f );
            radioButton.setScale(0.85, 0.85);
            radioButton.move( -radioButton.getGlobalBounds().getSize() / 2.f);
            window.draw(radioButton);
            radioButton.setFillColor(sf::Color::White);
            radioButton.move( radioButton.getGlobalBounds().getSize() / 2.f);
            radioButton.setScale(1, 1);
            radioButton.move( -radioButton.getGlobalBounds().getSize() / 2.f);
        }
        if (make_square !=- 1) {
            switch (make_square) 
            {
            case 0:
                radioButton2.setFillColor(sf::Color::Red);
                break;
            case 1:
                radioButton2.setFillColor(sf::Color::Blue);
                break;
            case 2:
                radioButton2.setFillColor(sf::Color::Green);
                break;
            }
            
            radioButton2.move(radioButton2.getGlobalBounds().getSize() / 2.f);
            radioButton2.setScale(0.85, 0.85);
            radioButton2.move(-radioButton2.getGlobalBounds().getSize() / 2.f);
            window.draw(radioButton2);
            radioButton2.setFillColor(sf::Color::White);
            radioButton2.move(radioButton2.getGlobalBounds().getSize() / 2.f);
            radioButton2.setScale(1, 1);
            radioButton2.move(-radioButton2.getGlobalBounds().getSize() / 2.f);
        }

        //colorMenu.draw();


        if (typingIndex != -1)
            drawVert();
    }

    bool getTriangle(sf::Mouse &mouse, sf::ConvexShape& triangle, sf::Vector2f centre) {
        if (!(str[0] != L"" && str[1] != L"" && str[2] != L""))
            return 0;

        wchar_t* endptr;
        sf::Vector2f a = { std::wcstof(str[0].c_str(), &endptr), std::wcstof(str[1].c_str(), &endptr) };
        
        triangle = CreateTriangle(sf::Vector2f({ a.x,  -a.y }),
                { a.x + std::wcstof(str[2].c_str(), &endptr) * cos(angle - (float)pi / 6), (a.y + std::wcstof(str[2].c_str(), &endptr) * sin((float)pi-(angle - (float)pi / 6))) - 2*a.y },
                { (float)a.x + std::wcstof(str[2].c_str(), &endptr) * cos(angle + (float)pi / 6), (a.y + std::wcstof(str[2].c_str(), &endptr) * sin((float)pi-(angle + (float)pi / 6))) - 2*a.y }
        );
       
        triangle.move({ 0, triangle.getPosition().y });
        triangle.setOutlineColor(sf::Color::Red);
        triangle.setOutlineThickness(-2);

        return 1;
    }
    

    int process(sf::Event& event) {
        if (event.type == sf::Event::MouseButtonPressed) 
        {
            if (colorButton.process({ (float)event.mouseButton.x, (float)event.mouseButton.y }))
            {
                return 2;
            }
            else if (is_mouseOver({(float)event.mouseButton.x, (float)event.mouseButton.y}, menuRect.getPosition(), menuRect.getGlobalBounds().getSize()))
            {
                typingIndex = -1;
                if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, setButton.getPosition(), setButton.getGlobalBounds().getSize()))
                {
                    wchar_t* endptr;
                    if (str[0] != L"" && str[1] != L"" && str[2] != L"") {
                        if (std::wcstof(str[2].c_str(), &endptr) == 0) {
                            return 4;
                        }
                        else
                            return 1;
                    }
                    else
                        return 3;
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
                else if (is_mouseOver({ (float)event.mouseButton.x, (float)event.mouseButton.y }, inputFieldLen.getPosition(), inputFieldLen.getGlobalBounds().getSize()))
                {
                    vertscore.setPosition(inputFieldLen.getPosition().x + inputTextLen.getGlobalBounds().getSize().x - 6, inputFieldLen.getPosition().y - 8);
                    typingIndex = 2;
                    return -1;
                }
                else if (VectorLen( sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }) - (circle.getPosition() + sf::Vector2f({ radius, radius }))) <= radius)
                {
                    circleClicked(sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }));
                    rotating = 1;
                    return -1;
                }
                else if (VectorLen( sf::Vector2f({(float)event.mouseButton.x, (float)event.mouseButton.y}) - (radioButton.getPosition() + sf::Vector2f({ radioButton.getRadius(), radioButton.getRadius() }))) <= radioButton.getRadius())
                {
                    show_mesh = !show_mesh;
                }
                else if (VectorLen( sf::Vector2f({(float)event.mouseButton.x, (float)event.mouseButton.y}) - (radioButton2.getPosition() + sf::Vector2f({ radioButton2.getRadius(), radioButton2.getRadius() }))) <= radioButton2.getRadius())
                {
                    if (++make_square == 3)
                        make_square = -1;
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
            rotating = 0;
        }
        else if (event.type == sf::Event::TextEntered) {
            keyEntered(event.text.unicode);
        }
    
        return 0;
    }

    void clear() {
        str[0].clear();
        str[1].clear();
        str[2].clear();

        inputTextX.setString("");
        inputTextY.setString("");
        inputTextLen.setString("");
    }
    bool is_mesh() {
        return show_mesh;
    }
};

