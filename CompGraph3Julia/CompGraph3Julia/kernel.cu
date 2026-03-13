#include <SFML/Graphics.hpp>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <iostream>
#include <windows.h>
#include <complex>
#include <vector>

unsigned ScreenShotCount = 1;

bool fileExists(const std::string& fileName) {
    DWORD fileAttr = GetFileAttributesA(fileName.c_str());
    if (fileAttr == INVALID_FILE_ATTRIBUTES) {
        return false;
    }
    return true;
}

void makeScreenShot(sf::RenderWindow& window) {
    if (ScreenShotCount >= 10000)
        return;

    sf::Texture texture;
    texture.create(window.getSize().x, window.getSize().y);
    texture.update(window);

    sf::Image screenshot = texture.copyToImage();

    if (fileExists("screenshot.png"))
        while (fileExists("screenshot (" + std::to_string(ScreenShotCount) + ").png"))
            ScreenShotCount++;
    else
        screenshot.saveToFile("screenshot.png");

    if (ScreenShotCount >= 10000)
        return;
    screenshot.saveToFile("screenshot (" + std::to_string(ScreenShotCount) + ").png");
}






// Структура для комплексних чисел
struct Complex {
    double real;
    double imag;

    __device__ Complex(double r, double i) : real(r), imag(i) {}

    __device__ Complex operator*(const Complex& other) const {
        return Complex(real * other.real - imag * other.imag, real * other.imag + imag * other.real);
    }

    __device__ Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    __device__ Complex complex_cos() const {
        return Complex(cos(real) * cosh(imag), -sin(real) * sinh(imag));
    }

    __device__ double magnitudeSquared() const {
        return real * real + imag * imag;
    }
};

// CUDA kernel для розрахунку фрактала
__global__ void mandelbrotKernel(sf::Uint8* pixels, int width, int height, double zoomFactor, double centerX, double centerY, int iterationsLimit) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    int idy = blockIdx.y * blockDim.y + threadIdx.y;

    if (idx >= width || idy >= height) return;

    int pixelIdx = 4 * (idy * width + idx);

    double x0 = (idx - width / 2.0) / zoomFactor + centerX;
    double y0 = (idy - height / 2.0) / zoomFactor + centerY;

    Complex z(0.0, 0.0);
    Complex c(x0, y0);
    int iterations = 0;

    while (z.magnitudeSquared() <= 4.0 && iterations < iterationsLimit) {
        z = z*z*z+c ;
        ++iterations;
    }

    float t = (float)iterations / iterationsLimit;

    sf::Uint8 red = (sf::Uint8)(10 * (1 - t) * t * t * t * 255);
    sf::Uint8 green = (sf::Uint8)(17 * (1 - t) * (1 - t) * t * t * 255);
    sf::Uint8 blue = (sf::Uint8)(9 * (1-t) * (1-t) * (1-t) * t * 255);

    pixels[pixelIdx] = red;
    pixels[pixelIdx + 1] = green;
    pixels[pixelIdx + 2] = blue;
    pixels[pixelIdx + 3] = 255;
}

class Mandelbrot {
public:
    Mandelbrot(int width, int height)
        : width(width), height(height), texture(), sprite(), pixels(new sf::Uint8[width * height * 4]) {
        texture.create(width, height);
        sprite.setTexture(texture);
    }

    ~Mandelbrot() {
        delete[] pixels;
    }

    void resize(int newWidth, int newHeight) {
        width = newWidth;
        height = newHeight;
        texture.create(width, height);
        sprite.setTexture(texture);
        delete[] pixels;
        pixels = new sf::Uint8[width * height * 4];
    }

    sf::Vector2f getPosition() { return sprite.getPosition(); }

    void generate(sf::Vector2<double> coordinatesCentre, double zoomFactor, int iterationsLimit) {
        dim3 blockSize(32, 32);
        dim3 gridSize((width + blockSize.x - 1) / blockSize.x, (height + blockSize.y - 1) / blockSize.y);

        sf::Uint8* d_pixels;
        cudaMalloc(&d_pixels, width * height * 4 * sizeof(sf::Uint8));
        cudaMemcpy(d_pixels, pixels, width * height * 4 * sizeof(sf::Uint8), cudaMemcpyHostToDevice);

        mandelbrotKernel << <gridSize, blockSize >> > (d_pixels, width, height, zoomFactor, coordinatesCentre.x, coordinatesCentre.y, iterationsLimit);
        cudaDeviceSynchronize();

        cudaMemcpy(pixels, d_pixels, width * height * 4 * sizeof(sf::Uint8), cudaMemcpyDeviceToHost);
        cudaFree(d_pixels);

        texture.update(pixels);
    }

    void move(sf::Vector2f offset) {
        sprite.move(offset);
    }
    void setPosition(sf::Vector2f position) {
        sprite.setPosition(position);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }

private:
    int width, height;
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Uint8* pixels;
};

int main() {
    int width = 2560;
    int height = 1440;
    bool moving = false;
    sf::Vector2f mouseDiff;

    // Налаштування параметрів контексту
    sf::ContextSettings settings;
    settings.depthBits = 24;         // Глибина буфера
    settings.stencilBits = 8;        // Буфер трафарету
    settings.antialiasingLevel = 4;  // Рівень антиаліасінгу
    settings.majorVersion = 4;       // Основна версія OpenGL
    settings.minorVersion = 5;       // Додаткова версія OpenGL

    sf::RenderWindow window(sf::VideoMode(width, height), "Mandelbrot Fractal", sf::Style::Default, settings);

    // Оптимізація налаштувань SFML
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);

    Mandelbrot mandelbrot(width, height);

    sf::Vector2<double> center(0.0, 0.0);
    double zoom = 200.0;
    unsigned maxIterations = log(zoom)*3;

    mandelbrot.generate(center, zoom, maxIterations);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::MouseWheelScrolled) {
                sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos) + mandelbrot.getPosition();

                // Перетворюємо піксельні координати в координати фрактала
                double x0 = (worldPos.x - width / 2.0) / zoom + center.x;
                double y0 = (worldPos.y - height / 2.0) / zoom + center.y;

                if (event.mouseWheelScroll.delta > 0) {
                    zoom *= 1.2;  // Збільшити масштаб
                }
                else {
                    zoom /= 1.2;  // Зменшити масштаб
                }

                // Зсув центру, щоб курсор залишався на тій же координаті
                center.x = x0 - (worldPos.x - width / 2.0) / zoom;
                center.y = y0 - (worldPos.y - height / 2.0) / zoom;

                // Адаптивне збільшення кількості ітерацій при збільшенні масштабу
                if (event.mouseWheelScroll.delta > 0)
                    maxIterations += 3;
                else
                    maxIterations -= 3;

                mandelbrot.generate(center, zoom, maxIterations);
            }
            else if (event.type == sf::Event::KeyPressed) {
                sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);

                // Перетворюємо піксельні координати в координати фрактала
                double x0 = (worldPos.x - width / 2.0) / zoom + center.x;
                double y0 = (worldPos.y - height / 2.0) / zoom + center.y;

                if (event.key.code == sf::Keyboard::W) {
                    zoom *= 1.2;  // Збільшити масштаб
                    maxIterations += 3;
                }
                else if (event.key.code == sf::Keyboard::S) {
                    zoom /= 1.2;  // Зменшити масштаб
                    maxIterations -= 3;
                }
                else if (event.key.code == sf::Keyboard::C) {
                    maxIterations -= 1;

                }
                else if (event.key.code == sf::Keyboard::V) {
                    maxIterations += 1;
                }
                else if (event.key.code == sf::Keyboard::P)
                    makeScreenShot(window);

                // Зсув центру, щоб курсор залишався на тій же координаті
                center.x = x0 - (worldPos.x - width / 2.0) / zoom;
                center.y = y0 - (worldPos.y - height / 2.0) / zoom;

                


                mandelbrot.generate(center, zoom, maxIterations);
            }
            else if (event.type == sf::Event::MouseButtonPressed) {
                if (!moving) {
                    mouseDiff = (sf::Vector2f)sf::Mouse::getPosition();
                    sf::Vector2f worldPos = window.mapPixelToCoords((sf::Vector2i)mouseDiff);

                    // Перетворюємо піксельні координати в координати фрактала
                    double x0 = (worldPos.x - width / 2.0) / zoom + center.x;
                    double y0 = (worldPos.y - height / 2.0) / zoom + center.y;
                    //mouseDiff = 

                    //moving = true;
                }

               // mouseDiff = 
            }
            else if (event.type == sf::Event::MouseButtonReleased)
                moving = false;


            if (moving) {
                mandelbrot.setPosition((sf::Vector2f)sf::Mouse::getPosition() + mouseDiff);
                
            }
        }

        window.clear();
        mandelbrot.draw(window);
        window.display();
    }

    return 0;
}
















//// CUDA kernel to calculate the Julia Set
//__global__ void calculateJuliaSet(int* imageData, int width, int height, float c_real, float c_imag, float zoom, int maxIterations, int xShift, int yShift) {
//    int x = (blockIdx.x * blockDim.x + threadIdx.x) % width;
//    int y = (blockIdx.x * blockDim.x + threadIdx.x) / width;
//    
//    if (x+ xShift < width + xShift && y - yShift < height - yShift) {
//        float zx = 1.5 * (x +xShift - width / 2) / (0.5 * zoom * width);
//        float zy = (y + yShift - height/ 2) / (0.5 * zoom * height );
//
//        int iterations = 0;
//        while (zx * zx + zy * zy < 4 && iterations < maxIterations) {
//            float temp = zx * zx - zy * zy + c_real;
//            zy = 2.0 * zx * zy + c_imag;
//            zx = temp;
//            iterations++;
//        }
//
//        imageData[y * width + x] = iterations;
//    }
//}
//
//void mapIterationsToColors(int* imageData, sf::Uint8* pixels, int width, int height, int maxIterations) {
//    for (int i = 0; i < width * height; ++i) {
//        int n = imageData[i];
//        float t = static_cast<float>(n) / maxIterations;
//        pixels[i * 4] = static_cast<sf::Uint8>(9 * (1 - t) * t * t * t * 255);     // Red channel
//        pixels[i * 4 + 1] = static_cast<sf::Uint8>(15 * (1 - t) * (1 - t) * t * t * 255); // Green channel
//        pixels[i * 4 + 2] = static_cast<sf::Uint8>(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255); // Blue channel
//        pixels[i * 4 + 3] = 255; // Alpha channel
//    }
//}
//
//
//int main() {
//     //float zoom = 1.0;
//    const float initialZoom = 1.0;
//    sf::RenderWindow window(sf::VideoMode(), "Julia Set with CUDA and SFML", sf::Style::Fullscreen);
//    int width = window.getSize().x;
//    int height = window.getSize().y;
//    window.setFramerateLimit(60);
//
//    sf::Texture texture;
//    texture.create(width, height);
//    sf::Sprite sprite(texture);
//
//    int* imageData;
//    cudaMallocManaged(&imageData, width * height * sizeof(int));
//
//    float c_real = -0.7;
//    float c_imag = 0.27015;
//    int maxIterations = 300;
//
//    int xShift = 0;
//    int yShift = 0;
//    unsigned colorShift = 0 ;
//
//    float zoom = initialZoom;
//
//    int threadsPerBlock = 1024;
//    int blocksPerGrid = (width * height + threadsPerBlock) / threadsPerBlock;
//
//    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//    cudaDeviceSynchronize();
//
//    sf::Uint8* pixels = new sf::Uint8[width * height * 4];
//    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//   
//    /*for (int i = 0; i < width * height; ++i) {
//        int n = imageData[i];
//        pixels[i * 4] = n % 256;
//        pixels[i * 4 + 1] = n % 256;
//        pixels[i * 4 + 2] = n % 256;
//        pixels[i * 4 + 3] = 255;
//    }*/
//
//    texture.update(pixels);
//
//    delete[] pixels;
//
//    window.clear();
//    window.draw(sprite);
//    window.display();
//
//
//    while (window.isOpen()) {
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed)
//                window.close();
//            else if (event.type == sf::Event::KeyPressed) {
//                if (event.key.code == sf::Keyboard::K) {
//                    makeScreenShot(window);
//                }
//                else if (event.key.code == sf::Keyboard::Z) {
//                    c_real -= 0.0001;
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::X) {
//                    c_real += 0.0001;
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::C) {
//                    c_imag -= 0.0001;
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::V) {
//                    c_imag += 0.0001;
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::Up) {
//                    // Zoom in
//                    zoom /= 0.8; // You can adjust the zoom factor as needed
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations); 
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::Down) {
//                    // Zoom out
//                    zoom *= 0.8; // You can adjust the zoom factor as needed
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::W) {
//                    yShift -= 100;
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::S) {
//                    yShift += 100;
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::A) {
//                    xShift -= 100;
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::D) {
//                    xShift += 100;
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::Q) {
//                    colorShift += 1;
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.key.code == sf::Keyboard::E) {
//                    colorShift -= 1;
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    sf::Uint8* pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//            }
//            else if (event.type == sf::Event::MouseButtonPressed) {
//                if (event.mouseButton.button == 0) {
//                    if (maxIterations > 0)
//                        maxIterations -= 10;
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//                else if (event.mouseButton.button == 1) {
//                    if (maxIterations < 5000)
//                        maxIterations += 10;
//
//                    calculateJuliaSet << <blocksPerGrid, threadsPerBlock >> > (imageData, width, height, c_real, c_imag, zoom, maxIterations, xShift, yShift);
//                    cudaDeviceSynchronize();
//
//                    pixels = new sf::Uint8[width * height * 4];
//                    mapIterationsToColors(imageData, pixels, width, height, maxIterations);
//
//                    texture.update(pixels);
//
//                    delete[] pixels;
//
//                    window.clear();
//                    window.draw(sprite);
//                    window.display();
//                }
//            }
//        }
//
//       
//    }
//
//    cudaFree(imageData);
//
//    return 0;
//}