#include "fractals.h"


int main() {
    int width = 2560;
    int height = 1440;
    float initialSize = 100.0f;
    int depth = 10; // Глибина рекурсії
    sf::RenderWindow window(sf::VideoMode(width, height), "CG3", sf::Style::Default);

    PythagorasTree tree(width, height, initialSize, depth, window);
    //tree.move(0, 0);
    tree.generate();

    return 0;
}