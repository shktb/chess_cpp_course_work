#include <iostream>
#include <SFML/Graphics.hpp>
#include "Game.h"

int main()
{
    // Создаем окно один раз
    sf::RenderWindow window(sf::VideoMode(1100, 800), "The Chess", sf::Style::Titlebar | sf::Style::Close);
    
    // Переменная состояния: 0 - Меню, 1 - PvP, 2 - С ботом
    int gameState = 0; 

    // Создаем объект игры
    Game chess(sf::Color(0xf3bc7aff), sf::Color(0xae722bff));

    // Настраиваем шрифты и текст для меню
    sf::Font font;
    if (!font.loadFromFile("Textures/roboto.ttf")) { // Убедись, что файл шрифта есть в папке с проектом!
        std::cout << "Ошибка: Не удалось загрузить шрифт в main.cpp!" << std::endl;
    }

     // Создаем кнопки для меню
    sf::RectangleShape btnPvP(sf::Vector2f(300, 60));
    btnPvP.setPosition(400, 300);
    btnPvP.setFillColor(sf::Color(0xae722bff));

    sf::RectangleShape btnPvE(sf::Vector2f(300, 60));
    btnPvE.setPosition(400, 400);
    btnPvE.setFillColor(sf::Color(0xae722bff));

    sf::RectangleShape btnExit(sf::Vector2f(300, 60));
    btnExit.setPosition(400, 500);
    btnExit.setFillColor(sf::Color(0xae722bff));

    // Текст для кнопок (упрощенно)
    sf::Text textPvP("Player vs Player", font, 24);
    textPvP.setPosition(470, 315);
    textPvP.setFillColor(sf::Color::White);

    sf::Text textPvE("Player vs Bot", font, 24);
    textPvE.setPosition(480, 415);
    textPvE.setFillColor(sf::Color::White);

    sf::Text textExit("Exit", font, 24);
    textExit.setPosition(520, 515);
    textExit.setFillColor(sf::Color::White);

    sf::Text textHeader("Project Chess", font, 32);
    textHeader.setPosition(470, 115);
    textHeader.setFillColor(sf::Color::White);

    sf::Text textName("Course work of student Shaktybekov Daulet EPI-2-25", font, 20);
    textName.setPosition(350, 215);
    textName.setFillColor(sf::Color::White);

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();

            if (e.type == sf::Event::MouseButtonPressed)
            {
                if (e.mouseButton.button == sf::Mouse::Left)
                {
                    int mx = e.mouseButton.x;
                    int my = e.mouseButton.y;

                    // --- ЛОГИКА ДЛЯ ГЛАВНОГО МЕНЮ ---
                    if (gameState == 0)
                    {
                        // Клик по кнопке PvP
                        if (mx >= 400 && mx <= 700 && my >= 300 && my <= 360) {
                            gameState = 1; // Переключаемся в игру
                        }
                        // Клик по кнопке PvE (Бот)
                        if (mx >= 400 && mx <= 700 && my >= 400 && my <= 460) {
                            gameState = 2; // Переключаемся в режим бота
                        }
                        // Клик по кнопке Выход
                        if (mx >= 400 && mx <= 700 && my >= 500 && my <= 560) {
                            window.close();
                        }
                    }
                    // --- ЛОГИКА ДЛЯ ИГРЫ (PvP или PvE) ---
                    // --- ЛОГИКА ДЛЯ ИГРЫ (PvP или PvE) ---
                    else if (gameState == 1 || gameState == 2)
                    {
                        // ИСПРАВЛЕНИЕ: Если активно меню превращения пешки
                        if (chess.isPromoting) 
                        {
                            if (e.mouseButton.button == sf::Mouse::Left)
                            {
                                int mx = e.mouseButton.x;
                                int my = e.mouseButton.y;

                                // Наше меню лежит от X: 200 до 600, и от Y: 340 до 460
                                if (mx >= 200 && mx <= 600 && my >= 340 && my <= 460)
                                {
                                    // Вычисляем, на какую из 4-х иконок нажал игрок (каждая кнопка по 100 пикселей в ширину)
                                    int clickedChoice = (mx - 200) / 100; // Получим 0, 1, 2 или 3
                                    
                                    // Вызываем функцию превращения (создадим её на следующем шаге)
                                    chess.executePromotion(clickedChoice); 
                                }
                            }
                        }
                        // Если меню превращения НЕ активно — работает обычная игра
                        else if (mx >= 0 && mx <= 800 && my >= 0 && my <= 800)
                        {
                            int x = my / 100, y = mx / 100;
                            if (!chess.getSelected() && chess.isOver == false)
                            {
                                chess.SelectPiece(chess.cells, x, y);
                            }
                            else
                            {
                                chess.moveSelected(chess.cells, x, y);
                            }
                        }
                        
                        // Кнопка рестарта (оставляем как было)
                        // Кнопка рестарта (твоя кнопка справа сверху)
                        if (mx >= 850 && mx <= 1024 && my >= 5 && my <= 55)
                        {
                            chess = Game(sf::Color(0xf3bc7aff), sf::Color(0xae722bff)); 
                            
                            // Перезагружаем шрифт и принудительно отдаем его элементам Game
                            font.loadFromFile("Textures/roboto.ttf"); 
                            textPvP.setFont(font);
                            textPvE.setFont(font);
                            textExit.setFont(font);
                            
                            // Передаем шрифт внутрь воссозданного класса шахмат
                            chess.font.loadFromFile("Textures/roboto.ttf");
                            chess.textRestart.setFont(chess.font);
                            chess.turn.setFont(chess.font);
                            chess.chance.setFont(chess.font);

                            gameState = 0; 
                        }
                    }
                }
            }
        }

        // --- ОТРИСОВКА ОКНА ---
        window.clear(sf::Color(0x31, 0x31, 0x31)); // Темный фон для меню

        if (gameState == 0)
        {
            // Рисуем кнопки меню
            window.draw(btnPvP);
            //window.draw(btnPvE);
            window.draw(btnExit);
            window.draw(textPvP);
            //window.draw(textPvE);
            window.draw(textExit);
            window.draw(textHeader);
            window.draw(textName);
        }
        else
        {
            // Рисуем шахматную игру
            window.draw(chess);
        }

        window.display();
    }
    return 0;
}