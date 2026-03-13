#include "func.h"
#include "Menu.h"

#define HUE_CHANGE 0

std::string getClipboardText()
 {
     if (!OpenClipboard(nullptr))
         return "";

     HANDLE hData = GetClipboardData(CF_TEXT);
     if (hData == nullptr)
         return "";

     char* pszText = static_cast<char*>(GlobalLock(hData));
     if (pszText == nullptr)
         return "";

     std::string text(pszText);

     GlobalUnlock(hData);
     CloseClipboard();

     return text;
}

sf::Color orange(255, 165, 0);
ColorMenu * colorMenu;
bool is_color_menu_open = 0;

void createMenu(Menu& menu, sf::Image& image, sf::Image& lastImage, bool& imageLoaded, sf::RenderWindow& window, sf::Font& font, std::thread *imgWndThread, ImageWindowVariables* imgVars) {
    menu.addButton("Load Image", [&]() {
        std::string filename = getTextInput(window, font, "Enter image file path:");
        
        if (!filename.empty() && image.loadFromFile(filename)) {
            lastImage = image;
            imageLoaded = true;

            if (imgWndThread) {
                imgVars->displayed = false;
                imgWndThread->join();
                delete imgWndThread;
                imgWndThread = NULL;
            }

            imgVars->displayed = true;
            imgWndThread = new std::thread(
                [](sf::Image* _image, ImageWindowVariables* _imgVars, bool* pImageLoaded)
                {
                    // Display the loaded image in a new window
                    sf::RenderWindow imageWindow(sf::VideoMode(_image->getSize().x, _image->getSize().y), "Loaded Image");
                    _imgVars->texture.loadFromImage(*_image);
                    sf::Sprite sprite(_imgVars->texture);
                    sf::Vector2i start, end;
                    sf::RectangleShape selectionRect;
                    sf::RectangleShape drawnRect;
                    sf::RectangleShape infoRect;
                    sf::Text colorValuesText;
                    sf::Font font;
                    if (!font.loadFromFile("GARABD.ttf")) {
                        std::cerr << "Failed to load font!" << std::endl;
                        _imgVars->displayed = false;
                        *pImageLoaded = false;
                        imageWindow.close();
                        return;
                    }

                    colorValuesText.setFont(font);
                    colorValuesText.setFillColor(sf::Color::Black);
                    colorValuesText.setCharacterSize(15);
                    infoRect.setFillColor(sf::Color::White);
                    infoRect.setSize({ 100.f, 56.f });
                    infoRect.setOutlineColor(sf::Color::Black);
                    colorValuesText.setPosition((infoRect.getSize() - colorValuesText.getGlobalBounds().getSize()) / 2.f);
                    colorValuesText.setString("hello");

                    bool selection = 0;

                    imageWindow.clear();
                    imageWindow.draw(sprite);
                    imageWindow.display();
                    while (imageWindow.isOpen() && _imgVars->displayed)
                    {
                        sf::Event event;
                        while (imageWindow.pollEvent(event)) {
                            if (event.type == sf::Event::Closed) {
                                _imgVars->displayed = false;
                                *pImageLoaded = false;
                                imageWindow.close();
                            }

                            if (_imgVars->selection > 0)
                            {
                                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                                    if (!selection) {
                                        start = sf::Mouse::getPosition(imageWindow);
                                        selection = true;
                                        drawnRect.setPosition(static_cast<float>(start.x), static_cast<float>(start.y));
                                        selectionRect.setPosition(static_cast<float>(start.x), static_cast<float>(start.y));
                                        //selectionRect.setOrigin(-1, -1);
                                        selectionRect.setSize({ 1, 1 });
                                        selectionRect.setScale({ 1.f, 1.f });
                                        //selectionRect.setOrigin((sf::Vector2f)start);
                                        drawnRect.setFillColor(sf::Color(40, 40, 200, 20));
                                        drawnRect.setOutlineColor(sf::Color::Blue);
                                        drawnRect.setOutlineThickness(-1);
                                        drawnRect.setSize(selectionRect.getGlobalBounds().getSize());
                                        drawnRect.setScale(fabs(selectionRect.getScale().x) / selectionRect.getScale().x, fabs(selectionRect.getScale().y) / selectionRect.getScale().y);

                                    }
                                    else {
                                        sf::Vector2i current = sf::Mouse::getPosition(imageWindow);
                                        selectionRect.setScale((current.x - selectionRect.getPosition().x), (current.y - selectionRect.getPosition().y));
                                        drawnRect.setSize(selectionRect.getGlobalBounds().getSize());
                                        drawnRect.setScale(fabs(selectionRect.getScale().x) / selectionRect.getScale().x, fabs(selectionRect.getScale().y) / selectionRect.getScale().y);
                                    }
                                }
                                else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                                    end = sf::Mouse::getPosition(imageWindow);
                                    _imgVars->selectedRect = sf::IntRect(std::min(start.x, end.x), std::min(start.y, end.y), std::abs(start.x - end.x), std::abs(start.y - end.y));
                                    _imgVars->selection = 2;
                                    selection = false;
                                }
                                else if (selection && event.type == sf::Event::MouseMoved) {
                                    sf::Vector2i current = sf::Mouse::getPosition(imageWindow);
                                    selectionRect.setScale((current.x - selectionRect.getPosition().x), (current.y - selectionRect.getPosition().y));
                                    drawnRect.setSize(selectionRect.getGlobalBounds().getSize());
                                    drawnRect.setScale(fabs(selectionRect.getScale().x) / selectionRect.getScale().x, fabs(selectionRect.getScale().y) / selectionRect.getScale().y);
                                }
                            }
                            else if(_imgVars->selection == -1)
                            {  
                                _imgVars->texture.loadFromImage(*_image);
                                sprite.setTexture(_imgVars->texture);
                                _imgVars->selection = 0;
                            }
                            
                        }

                        imageWindow.clear();
                        imageWindow.draw(sprite);

                        if (_imgVars->selection)
                            imageWindow.draw(drawnRect);
                        else if (_imgVars->colors_displayed)
                        {
                            sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition() - imageWindow.getPosition()) - sf::Vector2f({ 11,46 });

                            if (mousePos.x > 0 && mousePos.y > 0 && mousePos.x < imageWindow.getSize().x && mousePos.y < imageWindow.getSize().y)
                            {
                                infoRect.setPosition(mousePos);

                                if (mousePos.y - infoRect.getSize().y - 3 > 0) 
                                    infoRect.move(0, -infoRect.getSize().y);

                                else 
                                    infoRect.move(0, 33);


                                if (mousePos.x + infoRect.getSize().x > imageWindow.getSize().x) 
                                    infoRect.move(-infoRect.getSize().x, 0);

                                colorValuesText.setString("r = " + std::to_string(_image->getPixel((unsigned)mousePos.x, (unsigned)mousePos.y).r) + ";\ng = " + std::to_string(_image->getPixel((unsigned)mousePos.x, (unsigned)mousePos.y).g) + ";\nb = " + std::to_string(_image->getPixel((unsigned)mousePos.x, (unsigned)mousePos.y).b) + ";");
                                colorValuesText.setPosition(infoRect.getPosition()+((infoRect.getSize() - colorValuesText.getGlobalBounds().getSize()) / 2.f));
                            }

                            imageWindow.draw(infoRect);
                            imageWindow.draw(colorValuesText);
                        }

                        imageWindow.display();
                    }
                    _imgVars->displayed = false;
                }
            , &image, imgVars, &imageLoaded);
            showMessage(window, font, "Image loaded successfully.");
        }
        else {
            showMessage(window, font, "Failed to load image.");
        }
                }, 300, 50);

    menu.addButton("Convert Color Space", [&]() {
        if (imageLoaded) {
            for (unsigned int x = 0; x < image.getSize().x; ++x) {
                for (unsigned int y = 0; y < image.getSize().y; ++y) {
                    sf::Color color = image.getPixel(x, y);
                    sf::Vector3f xyz = RGBtoXYZ(color);
                    sf::Color newColor = XYZtoRGB(xyz);
                    image.setPixel(x, y, sf::Color());
                }
            }
            showMessage(window, font, "Color space conversion completed.");
        }
        else {
            showMessage(window, font, "Load an image first!");
        }
        }, 300, 120);

    menu.addButton("Check for Changes", [&]() {
        if (imageLoaded) {
            if (checkForColorChanges(lastImage, image)) {
                showMessage(window, font, "Image has changed since last check.");
            }
            else {
                showMessage(window, font, "No changes detected.");
            }
        }
        else {
            showMessage(window, font, "Load an image first!");
        }
        }, 300, 190);

    menu.addButton("Modify Saturation", [&]() {
        if (imageLoaded) {

            imgVars->selection = 1;
            showMessage(window, font, "Select the region to modify (in the image window).\n");

            if (imgVars->selection == 2) {
                lastImage = image;

                float factor;
                if (!sscanf_s(getTextInput(window, font, "Enter scale factor of saturation (orange):").c_str(), "%f", &factor)) {
                    showMessage(window, font, "Incorrect data.");
                    imgVars->selection = 0;
                    return;
                }

                image = modifySaturation(image, orange, factor, imgVars->selectedRect);
                imgVars->texture.loadFromImage(image);
                imgVars->selection = -1;
                showMessage(window, font, "Saturation modified successfuly (by " + std::to_string(factor) + ", orange)");
            }
            else {
                showMessage(window, font, "Saturation modification cancelled.");
                imgVars->selection = 0;
            }

            
        }
        else {
            showMessage(window, font, "Load an image first!");
        }
        }, 300, 260);

    menu.addButton("Display Color Values", [&]() {
        if (imageLoaded) {

            imgVars->colors_displayed = 1;
            showMessage(window, font, "You are free to look at the pixels' color values.\n\n\n[Press any button here to cancel]");

            sf::Event event;

            while (window.pollEvent(event)) {
                if (event.type = sf::Event::Closed)
                    return;

                if (event.type = sf::Event::KeyPressed)
                    break;
            }

            imgVars->colors_displayed = 0;

        }
        else {
            showMessage(window, font, "Load an image first!");
        }
        }, 300, 330);

    menu.addButton("Custom conversion", [&]() {
        if (imageLoaded) {
            lastImage = image;

            for (unsigned int x = 0; x < image.getSize().x; ++x) {
                for (unsigned int y = 0; y < image.getSize().y; ++y) {
                    sf::Color color = image.getPixel(x, y);
#if !HUE_CHANGE
                    sf::Vector3f hsl = RGBtoHSL(color);
                    hsl.x += 1.f / 6.f;
                    if (hsl.x > 1)
                        hsl.x -= 1;
#else
                    sf::Vector3f hsl = RGBtoHSLmodified(color);
#endif
                    color = HSLtoRGB(hsl);
                    image.setPixel(x, y, color);
                }
            }
            imgVars->texture.loadFromImage(image);
            showMessage(window, font, "Color space conversion completed.");
        }
        else {
            showMessage(window, font, "Load an image first!");
        }
        }, 300, 400);

    menu.addButton("Change Color", [&]() {
        colorMenu->call();  
        }, 300, 470, orange);

    menu.addButton("Save Image", [&]() {
        if (imageLoaded) {
            std::string filename = getTextInput(window, font, "Enter filename to save modified image:");
            if (!filename.empty() && image.saveToFile(filename)) {
                showMessage(window, font, "Image saved successfully.");
            }
            else {
                showMessage(window, font, "Failed to save image.");
            }
        }
        else {
            showMessage(window, font, "Load an image first!");
        }
        }, 300, 540);
}



void showMessage(sf::RenderWindow& window, const sf::Font& font, const std::string& message) {
    sf::Text text;
    text.setFont(font);
    text.setString(message + "\n\n\n\n\n\[Press any button to continue]");
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);
    text.setPosition(0, 0);
    text.setOrigin(text.getGlobalBounds().getSize()/2.f ); // Adjust position to better fit longer messages
    text.setPosition((sf::Vector2f)window.getSize()/2.f);

    window.clear();
    window.draw(text);
    window.display();

    sf::Clock clock;
    sf::Event act;
    //bool released_last = 0;
    while (window.isOpen()) 
    {
        while (window.pollEvent(act))
        {
            if (act.type == sf::Event::Closed)
                window.close();

            //else if (act.type != sf::Event::KeyReleased)
                

            else if (act.type == sf::Event::KeyPressed || act.type == sf::Event::MouseButtonPressed)// && released_last)
                goto endCycle;
        }
    }
endCycle:{}

}


std::string getTextInput(sf::RenderWindow& window, const sf::Font& font, const std::string& prompt) {
    sf::Text promptText, inputText;
    promptText.setFont(font);
    promptText.setString(prompt);
    promptText.setCharacterSize(20);
    promptText.setFillColor(sf::Color::White);
    promptText.setPosition(50, 250);

    inputText.setFont(font);
    inputText.setString("");
    inputText.setCharacterSize(20);
    inputText.setFillColor(sf::Color::White);
    inputText.setPosition(50, 280);

    std::string input;
    bool enterPressed = false;

    while (!enterPressed) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return "";
            }
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == '\b' && !input.empty()) {
                    input.pop_back();
                }
                else if (event.text.unicode < 128 && event.text.unicode != '\b') {
                    if(!(event.type == sf::Event::KeyPressed && event.key.control))
                        input += static_cast<char>(event.text.unicode);
                }
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                enterPressed = true;
            }
            if (event.type == sf::Event::KeyPressed && event.key.control && event.key.code == sf::Keyboard::V) {
#ifdef _WIN32
                input += getClipboardText();  
#endif
            }
        }

        inputText.setString(input);

        window.clear();
        window.draw(promptText);
        window.draw(inputText);
        window.display();
    }
    input.pop_back();
    return input;
}


sf::Vector3f RGBtoXYZ(const sf::Color& rgb) {
    float r = rgb.r / 255.0f;
    float g = rgb.g / 255.0f;
    float b = rgb.b / 255.0f;

    // Assuming sRGB
    r = (r > 0.04045f) ? std::pow((r + 0.055f) / 1.055f, 2.4f) : r / 12.92f;
    g = (g > 0.04045f) ? std::pow((g + 0.055f) / 1.055f, 2.4f) : g / 12.92f;
    b = (b > 0.04045f) ? std::pow((b + 0.055f) / 1.055f, 2.4f) : b / 12.92f;

    r *= 100.0f;
    g *= 100.0f;
    b *= 100.0f;

    float x = r * 0.4124f + g * 0.3576f + b * 0.1805f;
    float y = r * 0.2126f + g * 0.7152f + b * 0.0722f;
    float z = r * 0.0193f + g * 0.1192f + b * 0.9505f;

    return sf::Vector3f(x, y, z);
}

sf::Color XYZtoRGB(const sf::Vector3f& xyz) {
    float x = xyz.x / 100.0f;
    float y = xyz.y / 100.0f;
    float z = xyz.z / 100.0f;

    float r = x * 3.2406f + y * -1.5372f + z * -0.4986f;
    float g = x * -0.9689f + y * 1.8758f + z * 0.0415f;
    float b = x * 0.0557f + y * -0.2040f + z * 1.0570f;

    r = (r > 0.0031308f) ? 1.055f * std::pow(r, 1.0f / 2.4f) - 0.055f : 12.92f * r;
    g = (g > 0.0031308f) ? 1.055f * std::pow(g, 1.0f / 2.4f) - 0.055f : 12.92f * g;
    b = (b > 0.0031308f) ? 1.055f * std::pow(b, 1.0f / 2.4f) - 0.055f : 12.92f * b;

    r = std::min(std::max(r, 0.0f), 1.0f);
    g = std::min(std::max(g, 0.0f), 1.0f);
    b = std::min(std::max(b, 0.0f), 1.0f);

    return sf::Color(static_cast<sf::Uint8>(r * 255), static_cast<sf::Uint8>(g * 255), static_cast<sf::Uint8>(b * 255));
}

bool checkForColorChanges(sf::Image& original, const sf::Image& modified) {

    sf::Vector2u size = original.getSize();
    for (unsigned int x = 0; x < size.x; ++x) {
        for (unsigned int y = 0; y < size.y; ++y) {
            if (original.getPixel(x, y) != modified.getPixel(x, y))
            {
                original = modified;
                return true;
            }
        }
    }
    return false;
}

sf::Image modifySaturation(const sf::Image& image, const sf::Color& targetColor, float saturationChange, const sf::IntRect& region) {
    sf::Image modifiedImage = image;
    sf::Vector2u size = image.getSize();
    sf::Vector3f targetHSL = RGBtoHSL(targetColor);
    float targetHue = targetHSL.x;

    for (int x = region.left; x < region.left + region.width; ++x) {
        for (int y = region.top; y < region.top + region.height; ++y) {
            if (x >= 0 && x < static_cast<int>(size.x) && y >= 0 && y < static_cast<int>(size.y)) {
                sf::Color color = image.getPixel(x, y);
                sf::Vector3f hsl = RGBtoHSL(color);
                float hueDistance = std::abs(hsl.x - targetHue);

                // Adjust hueDistance to consider circular nature of hue
                if (hueDistance > 0.5f) {
                    hueDistance = 1.0f - hueDistance;
                }


                if (hueDistance < 1.f/6.f) {

                    float adjustmentFactor = 1.0f - hueDistance * 6.f;
                    hsl.y = std::min(std::max(hsl.y + (hsl.y * (saturationChange - 1.f) * adjustmentFactor), 0.0f), 1.0f);
                    color = HSLtoRGB(hsl);
                    modifiedImage.setPixel(x, y, color);
                }
            }
        }
    }
    return modifiedImage;
}




sf::Vector3f RGBtoHSL(const sf::Color& rgb) {
    float r = rgb.r / 255.0f;
    float g = rgb.g / 255.0f;
    float b = rgb.b / 255.0f;

    float max = std::max({ r, g, b });
    float min = std::min({ r, g, b });
    float h, s, l;
    l = (max + min) / 2.0f;

    if (max == min) {
        h = s = 0.0f; // achromatic
    }
    else {
        float d = max - min;
        s = l > 0.5f ? d / (2.0f - max - min) : d / (max + min);

        if (max == r) {
            h = (g - b) / d + (g < b ? 6.0f : 0.0f);
        }
        else if (max == g) {
            h = (b - r) / d + 2.0f;
        }
        else {
            h = (r - g) / d + 4.0f;
        }
        h /= 6.0f;
    }
    return sf::Vector3f(h, s, l);
}

sf::Vector3f RGBtoHSLmodified(const sf::Color& rgb) {
    float r = rgb.r / 255.0f;
    float g = rgb.g / 255.0f;
    float b = rgb.b / 255.0f;

    float max = std::max({ r, g, b });
    float min = std::min({ r, g, b });
    float h, s, l;
    l = (max + min) / 2.0f;

    if (max == min) {
        h = s = 0.0f; // achromatic
    }
    else {
        float d = max - min;
        s = l > 0.5f ? d / (2.0f - max - min) : d / (max + min);

        if (max == r) {
            h = (g - r) / d + (g < r ? 6.0f : 0.0f);
        }
        else if (max == g) {
            h = (b - g) / d + 2.0f;
        }
        else {
            h = (r - b) / d + 4.0f;
        }
        h /= 6.0f;
    }
    return sf::Vector3f(h, s, l);
}

sf::Color HSLtoRGB(const sf::Vector3f& hsl) {
    float r, g, b;
    float h = hsl.x;
    float s = hsl.y;
    float l = hsl.z;

    if (s == 0.0f) {
        r = g = b = l; // achromatic
    }
    else {
        auto hue2rgb = [](float p, float q, float t) {
            if (t < 0.0f) t += 1.0f;
            if (t > 1.0f) t -= 1.0f;
            if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
            if (t < 1.0f / 2.0f) return q;
            if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
            return p;
            };

        float q = l < 0.5f ? l * (1.0f + s) : l + s - l * s;
        float p = 2.0f * l - q;
        r = hue2rgb(p, q, h + 1.0f / 3.0f);
        g = hue2rgb(p, q, h);
        b = hue2rgb(p, q, h - 1.0f / 3.0f);
    }

    return sf::Color(static_cast<sf::Uint8>(r * 255), static_cast<sf::Uint8>(g * 255), static_cast<sf::Uint8>(b * 255));
}

void displayColorValues(const sf::Image& image, sf::RenderWindow& window, sf::Font &font) {
    sf::Vector2u size = image.getSize();
    //std::stringstream ss;
    for (unsigned int x = 0; x < size.x; ++x) {
        for (unsigned int y = 0; y < size.y; ++y) {
            sf::Color color = image.getPixel(x, y);
            sf::Vector3f xyz = RGBtoXYZ(color);
            std::cout << "Pixel (" << x << ", " << y << "): RGB("
                << (int)color.r << ", " << (int)color.g << ", " << (int)color.b
                << ") XYZ(" << xyz.x << ", " << xyz.y << ", " << xyz.z << ")\n";
        }
    }

    /*sf::Text text;
    text.setFont(font);
    text.setString(ss.str());
    text.setCharacterSize(12);
    text.setFillColor(sf::Color::White);
    text.setPosition(0, 0);

    window.clear();
    window.draw(text);
    window.display();*/

    sf::Clock clock;
    while (clock.getElapsedTime().asSeconds() < 5.0f) {
        // Just wait for 5 seconds to show the color values
    }
}

void saveImage(const sf::Image& image, const std::string& filename) {
    if (!image.saveToFile(filename)) {
        std::cerr << "Failed to save image!" << std::endl;
    }
}

sf::Image loadAndConvertImage(const std::string& filename, sf::Image& original) {
    sf::Image image;
    if (!image.loadFromFile(filename)) {
        std::cerr << "Failed to load image!" << std::endl;
        return sf::Image(); // Return an empty image if loading fails
    }
    original = image;

    return image;
}
