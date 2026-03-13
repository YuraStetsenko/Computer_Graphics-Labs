#ifndef GRADIENTRECT_YURA_H
#define GRADIENTRECT_YURA_H

#include <SFML/Graphics.hpp>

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

        float step_y = 256 / height, step_x = 256 / width;// , step_z = 256 / (width + height);//VectorLen({ (float)width, (float)height });
        for (unsigned y = 0; y < height; y++)
            for (unsigned x = 0; x < width; x++)
                gradientImage.setPixel(x, y, sf::Color((int)(255 - x * 3*step_x/4)%256, (int)(255- y * step_y)%256, (int)(step_x * 3*x/4)%256 )); //VectorLen({(float)x,(float)y})));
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

    sf::Color getClickedColor() {
        return clickedColor;
    }
};


#endif