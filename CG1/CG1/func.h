#ifndef FUNC_YURA_H
#define FUNC_YURA_H

#include "Menu.h"
#include "ColorMenu.h"

sf::Vector3f RGBtoXYZ(const sf::Color& rgb);
sf::Color XYZtoRGB(const sf::Vector3f& xyz);
bool checkForColorChanges(sf::Image& original, const sf::Image& modified);
sf::Image modifySaturation(const sf::Image& image, const sf::Color& targetColor, float saturationChange, const sf::IntRect &region);
void displayColorValues(const sf::Image& image, sf::RenderWindow& window, sf::Font &font);
void saveImage(const sf::Image& image, const std::string& filename);
sf::Image loadAndConvertImage(const std::string& filename, sf::Image& original);
bool isColorCloseTo(const sf::Color& color, const sf::Color& targetColor);


// Helper function to convert RGB to HSL
sf::Vector3f RGBtoHSL(const sf::Color& rgb);
// Helper function to convert HSL to RGB
sf::Color HSLtoRGB(const sf::Vector3f& hsl);

void createMenu(Menu& menu, sf::Image& image, sf::Image& originalImage, bool& imageLoaded, sf::RenderWindow& window, sf::Font& font, std::thread* imgWndThread, ImageWindowVariables* imageDisplayed);
void showMessage(sf::RenderWindow& window, const sf::Font& font, const std::string& message);
std::string getTextInput(sf::RenderWindow& window, const sf::Font& font, const std::string& prompt);

extern ColorMenu* colorMenu;
extern bool is_color_menu_open;

#ifdef _WIN32
#include <windows.h>
#include <SFML/System.hpp>
std::string getClipboardText();
#endif

#endif