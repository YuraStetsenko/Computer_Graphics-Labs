#include <SFML/Graphics.hpp>
#include "Axis.hpp"
#include "Menu.hpp"
#include "MessageBox.hpp"
#include "HandleActions.hpp"



int main() {
    sf::RenderWindow window(sf::VideoMode(), "Computer Graphics 5", sf::Style::Fullscreen);
    sf::Font font;
    sf::Event event;
    sf::Mouse mouse;
    sf::Clock timer;
    bool is_mesh = 0;
    bool is_moving = 0;
    bool to_draw = 0;
    TimeInfo timeInfo{ 0,0,0,0,0,timer };
    sf::Vector2f fullyTransformedPoints[3]{}; 
    sf::Vector2f changeMatrix[2] = { {-1, 0},
                                     {0, -1} };
    if (!font.loadFromFile("GARABD.TTF")) {
        return EXIT_FAILURE;
    }

    std::vector<sf::Vector2f> points(3, sf::Vector2f({ 0,0 }));
    std::vector<float> params;
    sf::ConvexShape triangle;
    MessageBox msgErr(window, L"", font);
    Axis axis(&window, font);
    float lastM = axis.getM();
    Menu menu(window, font);
    menu.move({ 100, 100 });
    triangle.setFillColor(sf::Color::Blue);
    triangle.setOutlineThickness(-2);
    triangle.setOutlineColor(sf::Color::Black);

    while (window.isOpen())
    {


        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();

            }
            if (msgErr.InteractionProc(event))
                break;

            int res = menu.process(event);
            if (res)
            {
                switch (res)
                {
                case 1:
                    handleStartStop(menu, msgErr, timeInfo, to_draw, is_moving);
                    break;
                case 2:
                    is_mesh = menu.is_mesh();
                    break;
                case 3:
                    handleTextEntered(window, menu, axis, triangle, params, points, timeInfo, changeMatrix, to_draw, is_moving);
                    break;
                case -1: 
                    //moving the menu
                    break;
                }

                break;
            }
            if (params.size() && event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::R)
                {
                    timeInfo.direction = !timeInfo.direction;
                    triangle = CreateShapeByCoordinates(getPointsInTime(timeInfo, points, changeMatrix, params[7], params[6], is_moving));
                    adjustTriangle(triangle, axis, sf::Color::Cyan, sf::Color::Black);
                }
                else if (event.key.code == sf::Keyboard::Space)
                {
                    timeInfo.manualTimer = 0;
                    timeInfo.direction = 0;
                    timeInfo.time_place = 0;
                    timeInfo.evenClockPeriod = 0;
                    timer.restart();

                    triangle = CreateShapeByCoordinates(getPointsInTime(timeInfo, points, changeMatrix, params[7], params[6], is_moving));
                    adjustTriangle(triangle, axis, sf::Color::Cyan, sf::Color::Black);
                }
            }

            axis.proc(window, event);     
            
        }

        

        window.clear(sf::Color::White);
        axis.draw(&window, mouse, is_mesh);
        if (to_draw)
        {
            
            if (is_moving)
                triangle = CreateShapeByCoordinates(getPointsInTime(timeInfo, points, changeMatrix, params[7], params[6], is_moving));
                
            adjustTriangle(triangle, axis, sf::Color::Cyan, sf::Color::Black);
            triangle.setPosition(axis.getCentre());
            window.draw(triangle);
        }
        menu.draw();
        msgErr.draw(mouse);
        window.display();
    }
}

