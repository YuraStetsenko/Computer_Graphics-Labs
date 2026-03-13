#include "func.hpp"
#include "Axis.hpp"
#include "Bezier.hpp"
#include "ComboBox.hpp"
#include "EditText.hpp"
#include "ListBox.hpp"
#include "Menu.hpp"
#include "MessageBox.hpp"



int main() {
    sf::RenderWindow window(sf::VideoMode(2560,1440), "Computer Graphics 2");//, sf::Style::Fullscreen);
    sf::Font font;
    sf::Event event;
    sf::Mouse mouse;
    if (!font.loadFromFile("C:\GARABD.TTF")) {
        return EXIT_FAILURE;
    }
    
    MessageBox msgErr(window, L"", font);
    Axis axis(&window, font);
    Bezier bCurve({ }, sf::Color::White, sf::Color::Red, 100);
    Menu menu(window, bCurve.getControlPoints(), bCurve.getDrawnPoints(), font);
    menu.retreiveVerts(bCurve.getDrawnPoints());
    menu.move({ 100, 100 });

    while (window.isOpen())
    {


        while (window.pollEvent(event)) {  
            if (event.type == sf::Event::Closed) {
                window.close();

            }
            if (msgErr.InteractionProc(event))
                break;
            
            int res = menu.process(event);
            if (res == 0) 
            {
                if (bCurve.proc(&window, axis.getM(), axis.getCentre(), event, menu.getMenuState()))
                    menu.updTable();
            }
            else
            {
                switch (res)
                {
                case 11:
                {
                    std::vector<std::vector<float>> matrixPart;
                    bCurve.coeffMatrix(matrixPart, menu.getParams()[4], menu.getParams()[0], menu.getParams()[1], menu.getParams()[2], menu.getParams()[3]);
                    std::wstring result;
                    for (int i = 0; i < matrixPart.size(); i++) 
                    {
                        for (int j = 0; j < matrixPart[i].size(); j++) 
                            result += L"[" + std::to_wstring(matrixPart[i][j]) + L"] ";
                        
                        result += L"\n";
                    }
                    msgErr.setString(result);
                    msgErr.Call();
                }
                    break;
                case 10:
                    msgErr.setString(L"Select a point first.");
                    msgErr.Call();
                    break;
                case 9:
                    msgErr.setString(L"Out of matrix bounds. Try again.");
                    msgErr.Call();
                    break;
                case 8:
                    msgErr.setString(L"Incorrect matrix indexes. Try again.");
                    msgErr.Call();
                    break;
                case 7:
                    msgErr.setString(L"Incorrect number of steps. Try again.");
                    msgErr.Call();
                    break;
                case 6:
                    msgErr.setString(L"Incorrect bounds of t. Try again.");
                    msgErr.Call();
                    break;
                case 5:
                        bCurve.retreiveParams(menu.getParams());
                        bCurve.recalculateDrawn();
                        menu.updTable();
                    break;
                case 4:
                    msgErr.setString(L"Select a vertice to change or delete it.");
                    msgErr.Call();
                    break;
                case 3:
                    msgErr.setString(L"Fill the prompts first.");
                    msgErr.Call();
                    break;    
                case 1:
                    bCurve.recalculateDrawn();
                    menu.scroll(-1);
                    break;
                case -1:
                    break;
                case -2:
                    bCurve.changeCalculationMethod(1);
                    msgErr.setString(L"Changed to " + std::wstring(bCurve.getCalcMethod()) + L" method.");
                    msgErr.Call();
                    break;
                case -3:
                    bCurve.changeCalculationMethod(0);
                    msgErr.setString(L"Changed to " + std::wstring(bCurve.getCalcMethod()) + L" method.");
                    msgErr.Call();
                    break;
                }
                break;
            }          
            
            axis.proc(window, event);
        }

        window.clear(sf::Color(0, 170, 255, 0));

        axis.draw(&window, mouse, menu.is_mesh());
        bCurve.draw(&window, axis.getM(), axis.getCentre());
        menu.draw(mouse);
        msgErr.draw(mouse);

        window.display();
    }
}

