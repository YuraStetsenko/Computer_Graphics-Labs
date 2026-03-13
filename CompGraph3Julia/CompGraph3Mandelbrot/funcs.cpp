#include "funcs.h"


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

