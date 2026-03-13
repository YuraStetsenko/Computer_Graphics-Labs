#include "func.h"
#include "ColorMenu.h"


int main() {
    sf::RenderWindow window(sf::VideoMode(800, 700), "Experiments with Color Models");

    sf::Font font;
    if (!font.loadFromFile("GARABD.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        return -1;
    }
    
    colorMenu = new ColorMenu(window, font);
    sf::Mouse mouse;
    Menu menu(font);
    sf::Image originalImage;
    sf::Image image;
    std::thread *imgWndThread = NULL;
    bool imageLoaded = false;
    ImageWindowVariables imageVars = { 0,0,0,{{0,0}, {0,0}}, };
    createMenu(menu, image, originalImage, imageLoaded, window, font, imgWndThread, &imageVars);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (colorMenu->isOpen()) 
            {   
                if (event.type == sf::Event::MouseButtonReleased)
                    colorMenu->process_released();
                else if (event.type == sf::Event::MouseButtonPressed)
                    is_color_menu_open = colorMenu->process(sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y }));
            }
            else
                menu.handleEvent(event);
        }

        window.clear();        
        menu.draw(window);
        if (colorMenu->isOpen())
        {
            menu.changeColor(colorMenu->chosenColor());
            colorMenu->draw(mouse);
        }
        window.display();
    }

    imageVars.displayed = 0;
    delete colorMenu;

    return 0;

}