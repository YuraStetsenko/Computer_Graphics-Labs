//#include "fractals.h"
//
//int filesCount = 1;
//
//bool moving_the_interface = 0;
//sf::Vector2f mouseDiff;

//
//void process(sf::RenderWindow& window, DragonFractal& dragon) {
//
//    while (window.isOpen()) {
//        sf::Mouse mouse;
//        sf::Event event;
//        while (window.pollEvent(event)) {
//
//            if (event.type == sf::Event::Closed) {
//                window.close();
//            }
//
//            else if (event.type == sf::Event::KeyPressed) {
//                if (event.key.code == sf::Keyboard::W) {
//                    dragon.move({ 0,10 });
//                }
//
//                else if (event.key.code == sf::Keyboard::A) {
//                    dragon.move({ 10,0 });
//                }
//
//
//                else if (event.key.code == sf::Keyboard::S) {
//                    dragon.move({ 0,-10 });
//                }
//
//
//                else if (event.key.code == sf::Keyboard::D) {
//                    dragon.move({ -10,0 });
//                }
//
//                else if (event.key.code == sf::Keyboard::K) {
//                    makeScreenShot(window);
//                }
//                else if (event.key.code == sf::Keyboard::Q) {
//                    dragon.moveAngle(-M_PI / 48);
//                }
//                else if (event.key.code == sf::Keyboard::E) {
//                    dragon.moveAngle(M_PI / 48);
//                }
//            }
//
//            else if (event.type == sf::Event::MouseButtonPressed) {
//                if (event.mouseButton.button == 3) {
//                    if (dragon.getIterations() < 19)
//                        dragon.setIterations(dragon.getIterations() + 1);
//                }
//                else if (event.mouseButton.button == 4) {
//                    if (dragon.getIterations() > 1)
//                        dragon.setIterations(dragon.getIterations() - 1);
//                }
//                else if (event.mouseButton.button == 0) {
//                        moving_the_interface = 1;
//                        mouseDiff = sf::Vector2f({ (float)event.mouseButton.x, (float)event.mouseButton.y })-dragon.getPosition();
//                }
//            }
//            else if (event.type == sf::Event::MouseButtonReleased) {
//                if (event.mouseButton.button == 0)
//                    moving_the_interface = 0;
//            }
//            else if (event.type == sf::Event::MouseWheelScrolled) {
//                if (event.mouseWheelScroll.delta > 0) {
//                    if (dragon.getWidth() < 4000)
//                        dragon.scale(1.2);
//                }
//                else if (event.mouseWheelScroll.delta < 0) {
//                    if (dragon.getWidth() > 100)
//                        dragon.scale(0.833333);
//                }
//            }
//
//            if (moving_the_interface)
//                dragon.setPosition((sf::Vector2f)mouse.getPosition() - mouseDiff);
//
//            window.clear(sf::Color::Black);
//
//
//            dragon.generate();
//            dragon.draw(window);
//            window.display();
//        }
//    }
//}
//
