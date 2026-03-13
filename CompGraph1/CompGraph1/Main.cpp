#include "funcs.h"




int main(){
	sf::RenderWindow window(sf::VideoMode(), "Computer Graphics 1", sf::Style::Fullscreen);

	sf::Mouse mouse;
	sf::Event event;
	sf::Color fillColor;
	std::vector<sf::ConvexShape> figures;
	//sf::ConvexShape trialTr;
	sf::Font font;
	if (!loadFont(font))
		return EXIT_FAILURE;

	Axis axis(&window, font);
	Menu menu(window, font);
	ColorMenu colorMenu(window, font);
	MessageBox msgErr(&window, L"", &font);
	menu.move({ 100,100 });

	while (window.isOpen())
	{
		sf::ConvexShape trialTr;
		sf::ConvexShape trialSquare;
		long float M = axis.getM();



		window.clear(sf::Color(0, 170, 255, 0));
		axis.draw(&window, mouse, menu.is_mesh());

		if (menu.getTriangle(mouse, trialTr, axis.getCentre())) {
			trialTr.setPosition(axis.getCentre());
			trialTr.setScale(M, M);
			trialTr.setOutlineThickness(-2.f / M);
			trialTr.setOutlineColor(sf::Color::Red);
			trialTr.setFillColor(colorMenu.chosenColor());
			if (trialTr.getGlobalBounds().intersects(sf::FloatRect({ 0.f,0.f }, (sf::Vector2f)window.getSize())))
				window.draw(trialTr);

			if (menu.is_square() != -1) 
			{
				sf::Vector2f a, b, c, d, A, B, C, D;//, helpVert;
				a = trialTr.getPoint(menu.is_square() );
				b = trialTr.getPoint((menu.is_square() + 1) % 3);
				c = trialTr.getPoint((menu.is_square() + 2) % 3); 
				A = a + ((b - a) * (1.f - 2.f / (2.f + sqrt(3.f))));
				B = A + (menu.getLength() * sqrt(3.f) / (2.f + sqrt(3.f))) * sf::Vector2f({cos(menu.getAngle() + menu.is_square()*2.f*pi/3.f), sin(menu.getAngle() + menu.is_square() * 2.f * pi / 3.f) });
				D = a + ((c - a) * (1.f - 2.f / (2.f + sqrt(3.f))));
				C = D + (menu.getLength() * sqrt(3.f) / (2.f + sqrt(3.f))) * sf::Vector2f({ cos(menu.getAngle() + menu.is_square() * 2.f * pi / 3.f), sin(menu.getAngle() + menu.is_square() * 2.f * pi / 3.f) });
				//helpVert = { A.x + 100, A.y };

				
				
				trialSquare = CreateShapeByCoordinates({ A,B,C,D });
				trialSquare.setPosition(axis.getCentre());
				trialSquare.setScale(M, M);
				trialSquare.setOutlineThickness(-2.f / M);
				trialSquare.setOutlineColor(sf::Color::Red);

				if (trialSquare.getGlobalBounds().intersects(sf::FloatRect({ 0.f,0.f }, (sf::Vector2f)window.getSize())))
					window.draw(trialSquare);
			}
		}

		for (int i = 0 ; i < figures.size();i++ ) {
			figures[i].setPosition(axis.getCentre());
			figures[i].setScale(M, M);
			figures[i].setOutlineThickness(-2.f / M);
			if (figures[i].getGlobalBounds().intersects(sf::FloatRect({ 0.f,0.f }, (sf::Vector2f)window.getSize())))
				window.draw(figures[i]);
		}

		
		menu.draw(mouse);
		msgErr.draw(&window, mouse);
		colorMenu.draw(mouse);
		window.display();




		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed) {
				window.close();
				break;
			}

			if (event.type == sf::Event::MouseButtonPressed && colorMenu.process({ (float)event.mouseButton.x ,(float)event.mouseButton.y }))
				break;
			else if (event.type == sf::Event::MouseButtonReleased && colorMenu.process_released())
				break;

			if (msgErr.InteractionProc(event))
				break;

			int res = menu.process(event);
			switch (res)
			{
			case 1:
			{
				trialTr.setFillColor(colorMenu.chosenColor());
				trialTr.setPosition(axis.getCentre());
				trialTr.setOutlineColor(sf::Color::Black);
				trialTr.setScale(M, M);
				trialTr.setOutlineThickness(-2.f / M);
				figures.push_back(trialTr);

				if (menu.is_square() != -1) {
					trialSquare.setFillColor(sf::Color::White);
					trialSquare.setPosition(axis.getCentre());
					trialSquare.setOutlineColor(sf::Color::Black);
					trialSquare.setScale(M, M);
					trialSquare.setOutlineThickness(-2.f / M);
					figures.push_back(trialSquare);
				}

				menu.clear();
				break;
			}
			case 3:
			{
				msgErr.setString(L"Fill the prompts first.");
				msgErr.Call();
				break;
			}
			case 4:
			{
				msgErr.setString(L"Length must be a positive number.");
				msgErr.Call();
			}
			case 2:
				colorMenu.call();
				break;
			case -1:
				break;
			case 0:
				axis.proc(window, event);
				break;
			}

		}
		

	}
}







//int main()
//{
//    sf::RenderWindow window(sf::VideoMode(), "Computer Graphics 1", sf::Style::Fullscreen);
//    sf::RectangleShape bufferShape({ 0,0 });
//    sf::RectangleShape x_axis(sf::Vector2f(window.getSize().x, 1));
//    sf::RectangleShape y_axis(sf::Vector2f(1, window.getSize().y));
//    sf::CircleShape radioButtonFrame(30);
//    sf::CircleShape radioButton(25);
//    sf::ConvexShape menu;
//    sf::ConvexShape applyButton;
//    sf::ConvexShape hideButton;
//    sf::ConvexShape editFrame;
//    sf::ConvexShape trialParallelogram;
//    std::vector<sf::ConvexShape> DrawnParallelograms;
//
//
//
//
//    bool moving_the_menu = 0;
//    bool moving_the_axis = 0;
//    bool menuMode = 0;
//    bool radioButtons[3] = { 0,0,0 };
//    bool editingTheText_Now = 0;
//    unsigned usedStrIndex = 0;
//
//    sf::Vector2f menuPos = { 100,100 };
//    sf::Vector2f axis_centre_pos = { 100,100 };
//    sf::Vector2f menu_mouse_difference;
//    sf::Vector2f centre_mouse_difference;
//    sf::Vector2f firstMenuEditsPos[8]{};
//    sf::Vector2f secondMenuEditsPos[6]{};
//    
//    CreateRoundedRectangle(menu, { 0,0 }, { window.getSize().x / 4.f, window.getSize().y / 4.f }, 0.33 , 20);
//    CreateRoundedRectangle(editFrame, { 0,0 }, { 150,25 }, 0.1, 20);
//    CreateRoundedRectangle(applyButton, { 0,0 }, { 200,70 }, 0.1, 20);
//    CreateRoundedRectangle(hideButton, { 0,0 }, { 200,70 }, 0.1, 20);
//    //CreateParallelogram(parallelogram,)
//    menu.setOutlineColor(sf::Color(200, 200, 200));
//    menu.setOutlineThickness(8);
//    applyButton.setFillColor(sf::Color(128,128,128,30));
//    applyButton.setOutlineColor(sf::Color::Black);
//    applyButton.setOutlineThickness(2);
//    hideButton.setOutlineColor(sf::Color::Black);
//    hideButton.setOutlineThickness(2);
//    editFrame.setFillColor(sf::Color(200, 200, 200, 64));
//    editFrame.setOutlineColor(sf::Color::Black);
//    editFrame.setOutlineThickness(2);
//    x_axis.setFillColor(sf::Color::Black);
//    y_axis.setFillColor(sf::Color::Black);
//    bufferShape.setFillColor(sf::Color::Black);
//    radioButtonFrame.setOutlineColor(sf::Color::Black);
//    radioButtonFrame.setOutlineThickness(-2);
//    radioButton.setFillColor(sf::Color::Black);
//    sf::Vector2f menuSize = menu.getGlobalBounds().getSize();
//    sf::Vector2f editSize = { 150,25 };
//    sf::Vector2f apply_hide_Size = { 200,60 };
//
//    axis_centre_pos = { (float)window.getSize().x / 2, (float)window.getSize().y / 2 };    
//    
//
//    sf::Font font;
//    if (!font.loadFromFile("C:\\Users\\abyte\\source\\repos\\CompGraph1\\CompGraph1\\GARABD.TTF")) {
//        // Error handling if font loading fails
//        return EXIT_FAILURE;
//    }
//    
//    
//    //MESSAGE BOX ERROR
//    MessageBox ErrorMessage(&window, L"\t\tНе вдалося побудувати паралелограм", &font);
//
//    //text
//
//    std::wstring firstMenuStrs[8];
//    std::wstring secondMenuStrs[6];
//
//    sf::Text applyText("Set", font, 40);
//    sf::Text text("", font, 20);
//    sf::Text vertscore("|", font, 18);
//
//    text.setFillColor(sf::Color::Black);
//    vertscore.setFillColor(sf::Color::Black);
//    applyText.setFillColor(sf::Color::Black);
//    std::wstring inputText;
//    sf::Mouse mouse;
//    sf::Clock underscore_tick;
//    unsigned timeCounter = 0;
//    text.setLetterSpacing(1.5);
//
//    int M = 30; //Масштаб
//    const int min_M = 10, max_M = 200; //Масштаб
//    sf::Text bufferText("0", font, (int)(M / 3));
//    char bufferStr[8]{};
//    float xDiff = ((menuSize.x / 3.f) - 60) / 2.f;
//
//
//    sf::Event event;
//
//    while (window.isOpen())
//    {
//            
//        window.clear(sf::Color(0,170,255,0));
//
//          
//
//
//        //Parallelogram
//        
//       // parallelogram.setFillColor(sf::Color(64, 64, 0, 128));
//      
//        //parallelogram.rotate(180);
//        //parallelogram.setOutlineThickness(10);
//       
//        
//        
//            
//        if (moving_the_axis) {
//            axis_centre_pos = (sf::Vector2f)mouse.getPosition() - centre_mouse_difference;
//        }
//
//        {
//            int index = -1;
//            for (int i = 0; i < 3; i++)
//                if (radioButtons[i])
//                    index = i;
//            if (index >= 0)
//                if (CreateParallelogram(trialParallelogram,
//                    { (float)_wtof(firstMenuStrs[0].c_str()),(float)_wtof(firstMenuStrs[4].c_str()) },
//                    { (float)_wtof(firstMenuStrs[1].c_str()),(float)_wtof(firstMenuStrs[5].c_str()) },
//                    { (float)_wtof(firstMenuStrs[2].c_str()),(float)_wtof(firstMenuStrs[6].c_str()) },
//                    //{ (float)_wtof(firstMenuStrs[3].c_str()),(float)_wtof(firstMenuStrs[5].c_str()) }
//                    index+1
//                ))
//                {
//                    trialParallelogram.setPosition(axis_centre_pos);
//                    trialParallelogram.setOutlineColor(sf::Color::Red);
//                    trialParallelogram.setOutlineThickness(-(2.f / M));
//                    trialParallelogram.setScale(M, M);
//
//                    window.draw(trialParallelogram);
//                }
//        }
//
//        for (int i = DrawnParallelograms.size(); i; i--)
//        {
//            DrawnParallelograms[i - 1].setPosition(axis_centre_pos);
//            DrawnParallelograms[i - 1].setOutlineColor(sf::Color::Black);
//            DrawnParallelograms[i - 1].setOutlineThickness(-(2.f / M));
//            DrawnParallelograms[i - 1].setScale(M, M);
//
//            window.draw(DrawnParallelograms[i - 1]);
//        }
//        
//
//
//        x_axis.setPosition({ 0, axis_centre_pos.y});
//        y_axis.setPosition({ axis_centre_pos.x,0 });//
//        window.draw(x_axis);
//        window.draw(y_axis);
//        bufferShape.setSize({16, 1 });
//        bufferText.setCharacterSize((int)(M / 2.0));
//        bufferText.setFillColor(sf::Color::Black);
//
//        for (int max = window.getSize().y, midX = axis_centre_pos.x, y = axis_centre_pos.y + M, i = -1; y <= max; y += M, i--)
//        {
//            _itoa_s(i, bufferStr, 10);
//            bufferText.setString(bufferStr);
//            bufferShape.setPosition({ (float)(midX - 8), (float)y });
//            bufferText.setPosition({ (float)(midX +7), (float)(y - bufferText.getGlobalBounds().getSize().y +2) });    
//            window.draw(bufferText);
//            window.draw(bufferShape);  
//        }
//        for (int midX = axis_centre_pos.x, y = axis_centre_pos.y -M, i = 1; y >= 0; y -= M, i++)
//        {
//            bufferShape.setPosition({ (float) (midX - 8), (float)y });
//            bufferText.setPosition({ (float)(midX + 12), (float)(y - bufferText.getGlobalBounds().getSize().y +2) });
//            _itoa_s(i, bufferStr, 10);
//            bufferText.setString(bufferStr);
//            window.draw(bufferText);
//            window.draw(bufferShape);
//        }
//         
//        bufferText.setPosition({ bufferText.getGlobalBounds().getPosition().x + bufferText.getGlobalBounds().getSize().x +20, 18 });
//        bufferText.setString("y");
//        bufferText.setCharacterSize(55);
//        window.draw(bufferText);
//
//        bufferText.setCharacterSize((int)(M / 2.0));
//        bufferShape.setSize({ 1, 16 });
//        for (int max = window.getSize().x, midY = axis_centre_pos.y, x = axis_centre_pos.x, i = 0; x <= max; x +=  M, i++)
//        {
//            bufferShape.setPosition({ (float)x, (float)(midY - 8) });
//            bufferText.setPosition({ (float)x + 2, (float)(midY+2) });
//            _itoa_s(i, bufferStr, 10);
//            bufferText.setString(bufferStr);
//            window.draw(bufferText);
//            window.draw(bufferShape);
//        }
//        for (int midY = axis_centre_pos.y, x = axis_centre_pos.x - M, i = -1; x >= 0; x -= M, i--)
//        {
//            bufferShape.setPosition({(float)x, (float)(midY - 8) });
//            bufferText.setPosition({(float)x+2, (float)(midY+2) });
//            _itoa_s(i, bufferStr, 10);
//            bufferText.setString(bufferStr);
//            window.draw(bufferText);
//            window.draw(bufferShape);
//        }
//        
//        bufferText.setPosition({ (float)(window.getSize().x - 75), axis_centre_pos.y - 100 });
//        bufferText.setString("x");
//        bufferText.setCharacterSize(65);
//        window.draw(bufferText);
//        
//
//        //Menu
//        {
//            if (moving_the_menu) {
//                menuPos = (sf::Vector2f)mouse.getPosition() - menu_mouse_difference;
//            }
//            menu.setPosition(menuPos);
//            window.draw(menu);
//
//            //Apply and Hide buttons
//            applyButton.setPosition((menuPos.x + ((menuSize.x - 16) - apply_hide_Size.x) / 2.f), -20 + menuPos.y + 3 * (menuSize.y - 16) / 4.f + ((menuSize.y - 16) / 4.f - apply_hide_Size.y) / 2.f);
//            hideButton.setPosition((menuPos.x + ((menuSize.x - 16) - apply_hide_Size.x) / 2.f), 20 + menuPos.y + ((menuSize.y - 16) / 4.f - apply_hide_Size.y) / 2.f - 8);
//            applyText.setPosition(
//                applyButton.getPosition().x + (apply_hide_Size.x - applyText.getGlobalBounds().getSize().x) / 2,
//                applyButton.getPosition().y + (apply_hide_Size.y - applyText.getGlobalBounds().getSize().y) / 4);
//            window.draw(applyButton);
//            /*window.draw(hideButton);*/
//            window.draw(applyText);
//
//
//            //Edits + Text
//            bufferText.setCharacterSize(24);
//            bufferText.setFillColor(sf::Color::Black);
//
//            for (int i = 0; i < 3; i++)
//            {
//                radioButtonFrame.setPosition({menuPos.x + i * (menuSize.x / 3.f) + xDiff, menuPos.y + (menuSize.y - 60) / 2.f });
//                radioButton.setPosition(radioButtonFrame.getPosition() + sf::Vector2f({ 5.f, 5.f }));
//
//                if (radioButtons[i])
//                    radioButton.setFillColor(sf::Color::Black);
//                else
//                    radioButton.setFillColor(sf::Color::White);
//
//                window.draw(radioButtonFrame);
//                window.draw(radioButton);
//            }
//
//
//            for (int i = 0; i < 2; i++)
//            {
//                for (int j = 0; j < 2; j++)
//                {
//                    editFrame.setPosition(
//                        menuPos.x + pow(-1, j) * 25 + (menuSize.x / 3 - editSize.x - 16 /* -thickness x2 */) / 2 + j * 2 * menuSize.x / 3 + j * 28,
//                        menuPos.y - 8 + (i * menuSize.y / 2) + (menuSize.y / 2 - (2 * editSize.y + 20)) / 2);
//                    firstMenuEditsPos[i * 2 + j + 4] = editFrame.getPosition();
//                    window.draw(editFrame);
//                    _itoa_s(i * 2 + j + 1, bufferStr, 10);
//                    bufferText.setString(sf::String("y") + bufferStr);
//                    bufferText.setPosition(firstMenuEditsPos[i * 2 + j + 4].x - 30, firstMenuEditsPos[i * 2 + j + 4].y - 5);
//                    window.draw(bufferText);
//                    text.setString(firstMenuStrs[i * 2 + j + 4]);
//                    text.setPosition(firstMenuEditsPos[i * 2 + j + 4].x + 5, firstMenuEditsPos[i * 2 + j + 4].y);
//                    window.draw(text);
//
//                    editFrame.setPosition(
//                        menuPos.x + pow(-1, j) * 25 + (menuSize.x / 3 - editSize.x - 16 /* -thickness x2 */) / 2 + j * 2 * menuSize.x / 3 + j * 28,
//                        menuPos.y + i * (menuSize.y / 2) + (menuSize.y / 2 - (2 * editSize.y + 20)) / 2 + ((menuSize.y / 2) - (menuSize.y / 2 - (2 * editSize.y + 20))) / 2);
//                    firstMenuEditsPos[i * 2 + j] = editFrame.getPosition();
//                    window.draw(editFrame);
//                    _itoa_s(i * 2 + j + 1, bufferStr, 10);
//                    bufferText.setString(sf::String("x") + bufferStr);
//                    bufferText.setPosition(firstMenuEditsPos[i * 2 + j].x - 30, firstMenuEditsPos[i * 2 + j].y - 5);
//                    window.draw(bufferText);
//                    text.setString(firstMenuStrs[i * 2 + j]);
//                    text.setPosition(firstMenuEditsPos[i * 2 + j].x + 5, firstMenuEditsPos[i * 2 + j].y);
//                    window.draw(text);
//                }
//            }
//
//
//        }
//
//
//        if (editingTheText_Now)
//        {
//            if (timeCounter > 4000000)
//            {
//                timeCounter = 0;
//                underscore_tick.restart();
//            }
//            if ((int)(underscore_tick.getElapsedTime().asMilliseconds() / 540) < timeCounter)
//            {
//                if (!menuMode)
//                    text.setString(firstMenuStrs[usedStrIndex]);
//                else
//                    text.setString(secondMenuStrs[usedStrIndex]);
//
//                vertscore.setPosition(firstMenuEditsPos[usedStrIndex].x + text.getLocalBounds().getSize().x + 3, firstMenuEditsPos[usedStrIndex].y);
//                window.draw(vertscore);
//            }
//            else if ((int)(underscore_tick.getElapsedTime().asMilliseconds() / 540) > timeCounter)
//                timeCounter += 2;
//        }
//
//        ErrorMessage.draw(&window, mouse);
// 
//        window.display();
//
//
//        
//        while (window.pollEvent(event))
//        {
//
//            if (event.type == sf::Event::Closed) {
//                window.close();
//                break;
//            }
//            
//            /*if (event.type == sf::Event::KeyPressed)
//                std::cout << "Key: " << event.key.code << "\n";*/
//
//            else if (ErrorMessage.InteractionProc(event));
//
//            else if (event.type == sf::Event::MouseWheelScrolled)
//            {
//                if (event.mouseWheelScroll.delta < 0) {
//                    if (M > min_M)
//                        M -= 2;
//                }
//                else
//                    if (M < max_M)
//                        M += 2;
//            }
//
//            else if (event.type == sf::Event::MouseButtonPressed)
//            {
//                /*std::cout << "x: " << event.mouseButton.x << ", y: " << event.mouseButton.y << "\n";
//
//                std::cout << event.mouseButton.button << "\n";*/
//
//                //error message box
//                
//
//                //Menu
//                if (event.mouseButton.x >= menuPos.x &&
//                    event.mouseButton.y >= menuPos.y &&
//                    event.mouseButton.x <= menuPos.x + menuSize.x &&
//                    event.mouseButton.y <= menuPos.y + menuSize.y)
//                {
//
//
//                    //Edits
//                    editingTheText_Now = 0;
//
//                    for (int i = 0; i < 3; i++)
//                    {
//                        if (event.mouseButton.x >= menuPos.x + i * (menuSize.x / 3.f) + xDiff && event.mouseButton.x <= menuPos.x + i * (menuSize.x / 3.f) + xDiff + 60 &&
//                            event.mouseButton.y >= menuPos.y + (menuSize.y - 60) / 2.f && event.mouseButton.y <= 60 + menuPos.y + (menuSize.y - 60) / 2.f)
//                        {
//                            radioButtons[i] = 1;
//                            for (int j = 0; j < 3; j++)
//                                if (i != j)
//                                    radioButtons[j] = 0;
//
//                            break;
//                        }
//                    }
//                        
//
//                    for (int i = 0; i < 8; i++)
//                        if (event.mouseButton.y >= firstMenuEditsPos[i].y &&
//                            event.mouseButton.y <= firstMenuEditsPos[i].y + editSize.y &&
//                            event.mouseButton.x >= firstMenuEditsPos[i].x &&
//                            event.mouseButton.x <= firstMenuEditsPos[i].x + editSize.x)
//                        {
//                            editingTheText_Now = 1;
//                            usedStrIndex = i;
//                            break;
//                        }
//
//
//                    if (editingTheText_Now)
//                    {
//                        continue;
//                    }
//                    //Apply button
//                    else if (event.mouseButton.y >= applyButton.getPosition().y &&
//                        event.mouseButton.y <= applyButton.getPosition().y + apply_hide_Size.y + 10 &&
//                        event.mouseButton.x >= applyButton.getPosition().x &&
//                        event.mouseButton.x <= applyButton.getPosition().x + apply_hide_Size.x)
//                    {
//                        int index = -1;
//                        for (int i = 0; i < 3; i++)
//                            if (radioButtons[i])
//                                index = i;
//                        if (index >= 0)
//                            DrawnParallelograms.push_back(trialParallelogram);
//                    }
//                    else
//                    {
//                        moving_the_menu = 1;
//                        menu_mouse_difference = (sf::Vector2f)mouse.getPosition() - menuPos;
//                        editingTheText_Now = 0;
//                    }
//
//
//
//
//
//
//                }
//                else
//                {
//                    moving_the_axis = 1;
//                    editingTheText_Now = 0;
//                    centre_mouse_difference = (sf::Vector2f)mouse.getPosition() - axis_centre_pos;
//                }
//
//
//            }
//
//
//            else if (event.type == sf::Event::MouseButtonReleased)
//            {
//                moving_the_menu = 0;
//                moving_the_axis = 0;
//            }
//
//
//            else if (event.type == sf::Event::TextEntered && editingTheText_Now)
//            {
//                if (!menuMode)
//                {
//                    if (event.text.unicode == '\b') {
//                        // Backspace
//                        if (!firstMenuStrs[usedStrIndex].empty())
//                            firstMenuStrs[usedStrIndex].pop_back();
//                    }
//                    else if (firstMenuStrs[usedStrIndex].size() < 12 &&
//                            (event.text.unicode >= '0' && event.text.unicode <= '9' ||
//                            event.text.unicode == '-' && firstMenuStrs[usedStrIndex].empty() ||
//                            event.text.unicode == '.' && !firstMenuStrs[usedStrIndex].empty() && !std::wcschr(firstMenuStrs[usedStrIndex].c_str(), '.')) &&
//                        !(event.text.unicode >= '0' && event.text.unicode <= '9' && firstMenuStrs[usedStrIndex].size() == 1 && firstMenuStrs[usedStrIndex][0] == '0' ||
//                            event.text.unicode >= '0' && event.text.unicode <= '9' && firstMenuStrs[usedStrIndex].size() == 2 && firstMenuStrs[usedStrIndex][0] == '-' && firstMenuStrs[usedStrIndex][1] == '0' ||
//                            event.text.unicode == '.' && firstMenuStrs[usedStrIndex].size() == 1 && firstMenuStrs[usedStrIndex][0] == '-' 
//                            ))
//                    {
//                        // Add character to input text
//                        firstMenuStrs[usedStrIndex] += event.text.unicode;
//                    }      
//                    // Update text object
//                    text.setString(firstMenuStrs[usedStrIndex]);
//                }
//                else
//                {
//                    if (event.text.unicode == '\b') {
//                        // Backspace
//                        if (!secondMenuStrs[usedStrIndex].empty())
//                            secondMenuStrs[usedStrIndex].pop_back();
//                    }
//                    else if (secondMenuStrs[usedStrIndex].size() < 12 &&
//                            (event.text.unicode >= '0' && event.text.unicode <= '9' ||
//                                event.text.unicode == '-' && secondMenuStrs[usedStrIndex].empty() ||
//                                event.text.unicode == '.' && !secondMenuStrs[usedStrIndex].empty() && !std::wcschr(secondMenuStrs[usedStrIndex].c_str(), '.')) &&
//                            !(event.text.unicode >= '0' && event.text.unicode <= '9' && secondMenuStrs[usedStrIndex].size() == 1 && secondMenuStrs[usedStrIndex][0] == '0' ||
//                                event.text.unicode >= '0' && event.text.unicode <= '9' && secondMenuStrs[usedStrIndex].size() == 2 && secondMenuStrs[usedStrIndex][0] == '-' && secondMenuStrs[usedStrIndex][1] == '0' ||
//                                event.text.unicode == '.' && secondMenuStrs[usedStrIndex].size() == 1 && secondMenuStrs[usedStrIndex][0] == '-'
//                                ))
//                    {
//                        // Add character to input text
//                        secondMenuStrs[usedStrIndex] += event.text.unicode;
//                    }
//                    // Update text object
//                    text.setString(secondMenuStrs[usedStrIndex]);
//                }
//                
//            }
//
//
//            
//        }
//    }
//
//   
//}