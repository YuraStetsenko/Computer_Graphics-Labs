#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cmath>
#include <thread>
#include <complex>
#include <iostream>

#define sqrt_2 sqrt(2)
#define THREADS_DIV_LIMIT 4



constexpr double M_PI = 3.14159265358979323846;

void makeScreenShot(sf::RenderWindow& window);

class JuliaSet {
private:
    sf::RenderWindow& window;
    double maxReal, minReal, maxImaginary, minImaginary;
    unsigned int maxIterations;
    std::complex<double> c;

    double scale(int value, int maxValue, double minCoord, double maxCoord) {
        return minCoord + (maxCoord - minCoord) * value / maxValue;
    }

    unsigned int computeIterations(std::complex<double> z) {
        unsigned int iterations = 0;
        while (std::abs(z) <= 2.0 && iterations < maxIterations) {
            z = z * z + c;
            ++iterations;
        }
        return iterations;
    }

    sf::Color getColor(unsigned int iterations) {
        if (iterations == maxIterations) return sf::Color::Black;
        return sf::Color(255 * iterations / maxIterations, 0, 255 * (1 - iterations / maxIterations));
    }

public:
    JuliaSet(sf::RenderWindow& win, double minR, double maxR, double minI, double maxI, unsigned int maxIter, std::complex<double> constant)
        : window(win), minReal(minR), maxReal(maxR), minImaginary(minI), maxImaginary(maxI), maxIterations(maxIter), c(constant) {}

    void generateAndRender() {
        sf::Image image;
        image.create(window.getSize().x, window.getSize().y);

        for (unsigned int y = 0; y < window.getSize().y; ++y) {
            for (unsigned int x = 0; x < window.getSize().x; ++x) {
                std::complex<double> z(scale(x, window.getSize().x, minReal, maxReal),
                    scale(y, window.getSize().y, minImaginary, maxImaginary));
                unsigned int iterations = computeIterations(z);

                sf::Color color = getColor(iterations);
                image.setPixel(x, y, color);
            }
        }

        sf::Texture texture;
        texture.loadFromImage(image);
        sf::Sprite sprite(texture);
        window.draw(sprite);
    }

    void zoom(double zoomFactor, double centerX, double centerY) {
        double width = maxReal - minReal;
        double height = maxImaginary - minImaginary;
        double newWidth = width * zoomFactor;
        double newHeight = height * zoomFactor;

        double centerReal = scale(centerX, window.getSize().x, minReal, maxReal);
        double centerImaginary = scale(centerY, window.getSize().y, minImaginary, maxImaginary);

        minReal = centerReal - newWidth / 2;
        maxReal = centerReal + newWidth / 2;
        minImaginary = centerImaginary - newHeight / 2;
        maxImaginary = centerImaginary + newHeight / 2;

        // Debug output
        //std::cout << "Zoom factor: " << zoomFactor << std::endl;
        //std::cout << "Center: (" << centerX << ", " << centerY << ")" << std::endl;
        //std::cout << "New bounds: [" << minReal << ", " << maxReal << "] x [" << minImaginary << ", " << maxImaginary << "]" << std::endl;
    }

};

class DragonFractal {
private:
    sf::Image image;
    std::vector<sf::VertexArray> lines;
    std::vector<std::thread> threads;
    sf::Color color;
    sf::Vector2f position{ 0,0 };
    float lineLenght;
    float angle;
    unsigned iterations;
    unsigned ThrDivLim=4;

    void dragon_curve ( sf::Vector2f drawPos,  float drawLenght,  float angle,  int Iterations, sf::Color Color) {

        if (Iterations == 0)
        {

            lines.push_back(sf::VertexArray({ }));
            lines[lines.size() - 1].setPrimitiveType(sf::PrimitiveType::Lines);
            lines[lines.size() - 1].append({ drawPos, Color });
            lines[lines.size() - 1].append(sf::Vertex({ drawPos.x + drawLenght * cos(angle), drawPos.y + drawLenght * sin(angle) }, Color));

            return;
        }

        dragon_curve( { drawPos.x, drawPos.y }, drawLenght / sqrt_2, angle - M_PI / 4.0, Iterations - 1, Color);
        dragon_curve( { drawPos.x + drawLenght * cos(angle), drawPos.y + drawLenght * sin(angle) }, drawLenght / sqrt_2, M_PI + angle + M_PI / 4.0, Iterations - 1, Color);
    }


   /* void computeVertices(sf::Vector2f drawPos, float drawLenght, float angle, int Iterations, sf::Color Color) {


        if (Iterations == 0)
        {

            lines.push_back(sf::VertexArray({ }));
            lines[lines.size() - 1].setPrimitiveType(sf::PrimitiveType::Lines);
            lines[lines.size() - 1].append({ drawPos, Color });
            lines[lines.size() - 1].append(sf::Vertex({ drawPos.x + drawLenght * cos(angle), drawPos.y + drawLenght * sin(angle) }, Color));

            return;
        }

        if (ThrDivLim > 0) {
            --ThrDivLim;
            threads.push_back(std::thread(computeVertices, lines, drawPos, drawLenght / sqrt_2, angle - M_PI / 4.0, Iterations - 1, Color));
            threads.push_back(std::thread(computeVertices, lines, sf::Vector2f({ drawPos.x + drawLenght * cos(angle), drawPos.y + drawLenght * sin(angle) }), drawLenght / sqrt_2, M_PI + angle + M_PI / 4.0, Iterations - 1, Color));
        }
        else
        {
            dragon_curve(lines, { drawPos.x, drawPos.y }, drawLenght / sqrt_2, angle - M_PI / 4.0, Iterations - 1, Color);
            dragon_curve(lines, { drawPos.x + drawLenght * cos(angle), drawPos.y + drawLenght * sin(angle) }, drawLenght / sqrt_2, M_PI + angle + M_PI / 4.0, Iterations - 1, Color);
        }
    }*/


    /*void threadVertices() {
       
        threads.push_back(std::thread(computeVertices, lines, position, lineLenght, angle, iterations, sf::Color::Red));
        
        int i = 0;
        for (auto IT = threads.begin(); i < pow(2, ThrDivLim); ) {
            while (IT == threads.end() || !IT->joinable())
                {}
            threads[i++].join();
            IT++;
        }

        threads.clear();
    }*/

    

public:
    DragonFractal(unsigned Iterations, float LineLenght, float Angle, sf::Vector2f Position, sf::Color Color) :iterations(Iterations), angle(Angle), lineLenght(LineLenght), position(Position) {
        color = Color;
        generate();
    }

    void generate() {
        lines.clear();
        dragon_curve(position, lineLenght, angle, iterations, color);
        //threadVertices();
    }

    void setPosition(sf::Vector2f pos) {
        position = pos;
        generate();
    }

    void setIterations(unsigned count) {
        if (count == 0)
            return;

        iterations = count;
        generate();
    }

    void setColor(sf::Color Color) {
        color = Color;
        generate();
    }
    sf::Vector2f getPosition() {
        return position;
    }
    void move(sf::Vector2f diff) {
        for (int i = 0; i < lines.size(); i++) {
            lines[i][0].position += diff;
            lines[i][1].position += diff;
        }
        position += diff;
    }
    void moveAngle(float Angle) {
        angle += Angle;
        generate();
    }

    void draw(sf::RenderWindow& window) {
        sf::Image texture;
        
        for (int i = 0; i < lines.size(); i++)
            window.draw(lines[i]);
    }

    unsigned getIterations() const {
        return iterations;
    }
    
    void scale(float factor) {
        lineLenght *= factor;
        generate();
    }
    float getWidth() const{
        return lineLenght;
    }
    int getVerticiesCount()const {
        return lines.size() * 2;
    }
};


void DragonEvents_proc(sf::RenderWindow& window, DragonFractal& dragon);

void JuliaEvents_proc(sf::RenderWindow& window, JuliaSet& julia);

class PythagorasTree {
public:
    PythagorasTree(int width, int height, float inititaLSize, int depth, sf::RenderWindow& Window)
        : width(width), height(height), initialSize(inititaLSize), depth(depth), window(Window) {
        //window.setFramerateLimit(60);
        angle = M_PI / 2;
        // Початкова точка дерева
        startX = width / 2.0;
        startY = height * 3.0 / 4.0;
    }

    void drawTree(float x, float y, float angle, float size, int Depth) {
        if (Depth <= 0) {
            return;
        }

        // Обчислення координат кінцевих точок ліній
        float x1 = x + size * std::cos(angle);
        float y1 = y - size * std::sin(angle);

        // Створення лінії для гілки дерева
        sf::RectangleShape branch(sf::Vector2f(size, size * 0.1f));
        
        branch.setPosition(x, y);
        branch.setFillColor(sf::Color(139, 69, 19)); // Коричневий колір для гілок
        branch.setRotation(-angle * 180.0 / M_PI);
        if (branch.getGlobalBounds().intersects(sf::FloatRect({ 0,0 }, { width,height })))
            window.draw(branch);
            

        // Рекурсивне малювання дочірніх гілок
        drawTree(x1, y1, angle - M_PI / 4, size * 0.7f, Depth - 1);
        drawTree(x1, y1, angle + M_PI / 4, size * 0.7f, Depth - 1);
    }

    void move(float x, float y) {
        startX += x;
        startY += y;
        //generate();
    }

    void moveAngle(float offset) {
        angle += offset;
    }

    int getIterations() {
        return depth;
    }
    void setIterations(int newDepth) {
        depth = newDepth;
    }

    void generate() {
        sf::Mouse mouse;
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
                else if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::W) {
                        move(0, -10);
                    }
                    else if (event.key.code == sf::Keyboard::A) {
                        move(-10,0);
                    }
                    else if (event.key.code == sf::Keyboard::S) {
                        move(0, 10);
                    }
                    else if (event.key.code == sf::Keyboard::D) {
                        move(10 , 0);
                    }
                    else if (event.key.code == sf::Keyboard::K) {
                        makeScreenShot(window);
                    }
                    else if (event.key.code == sf::Keyboard::Q) {
                        moveAngle(-M_PI / 48);
                    }
                    else if (event.key.code == sf::Keyboard::E) {
                        moveAngle(M_PI / 48);
                    }
                    else if (event.key.code == sf::Keyboard::V) {
                        if (getIterations() < 30)
                            setIterations(getIterations() + 1);
                    }
                    else if (event.key.code == sf::Keyboard::C) {
                        if (getIterations() > 1)
                            setIterations(getIterations() - 1);
                    }
                }

                else if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == 0) {
                        moving_the_interface = 1;
                        mouseDiff = sf::Vector2f( {startX - sf::Mouse::getPosition().x , startY - sf::Mouse::getPosition().y});
                    }
                }
                else if (event.type == sf::Event::MouseButtonReleased) {
                    if (event.mouseButton.button == 0)
                        moving_the_interface = 0;
                }
                else if (event.type == sf::Event::MouseWheelScrolled) {

                    sf::Vector2f mousePos = { (float)event.mouseWheelScroll.x, (float)event.mouseWheelScroll.y };
                    sf::Vector2f diff = mousePos - sf::Vector2f({ startX, startY });

                    if (event.mouseWheelScroll.delta > 0 && width < 4000) {
                            initialSize *= 1.2;
                            diff *= 1.2f;
                    }
                    else if (event.mouseWheelScroll.delta < 0 && width > 100) {
                            initialSize /= 1.2;
                            diff /= 1.2f;
                    }
                   
                    // Зсув центру, щоб курсор залишався на тій же координаті

                    startX = mousePos.x - diff.x;
                    startY = mousePos.y - diff.y;
                }
                
            }
            

            window.clear(sf::Color::White);
            if (moving_the_interface) {
                startX = sf::Mouse::getPosition().x + mouseDiff.x;
                startY = sf::Mouse::getPosition().y + mouseDiff.y;
            }
            // Малювання дерева
            drawTree(startX, startY, angle, initialSize, depth);

            window.display();
        }
    }


private:
    sf::Vector2f mouseDiff;
    float initialSize;
    float angle;
    float width, height;
    int depth;
    float startX;
    float startY;
    bool moving_the_interface = 0;
    sf::RenderWindow& window;
};