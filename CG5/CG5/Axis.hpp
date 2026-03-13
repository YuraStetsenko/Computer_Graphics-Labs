#ifndef AXIS_H_YURA
#define AXIS_H_YURA
#include <SFML/Graphics.hpp>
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
        if (moving_the_axis)
        {
            axis_centre_pos = (sf::Vector2f)mouse.getPosition() - mouse_diff;
            x_axis[0].position = sf::Vector2f({ 0, axis_centre_pos.y });
            x_axis[1].position = sf::Vector2f({ (float)window->getSize().x, axis_centre_pos.y });
            y_axis[0].position = sf::Vector2f({ axis_centre_pos.x, 0 });
            y_axis[1].position = sf::Vector2f({ axis_centre_pos.x,(float)window->getSize().y });
        }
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
        i = 0;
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



#endif