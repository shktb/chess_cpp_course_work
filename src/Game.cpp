#include <iostream>
#include <unistd.h>
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Pieces.h"
#include "Square.h"

Game::Game(sf::Color c1, sf::Color c2)
{
    if (!font.loadFromFile("Textures/roboto.ttf")) {
        std::cout << "Ошибка: Класс Game не смог загрузить Textures/roboto.ttf" << std::endl;
    }
    // Настраиваем всплывающее окошко выбора фигуры (размер 400х120 пикселей)
    promotionMenuBackground.setSize(sf::Vector2f(400.f, 120.f));
    promotionMenuBackground.setFillColor(sf::Color(50, 50, 50, 240)); // Темно-серый с легкой прозрачностью
    promotionMenuBackground.setOutlineColor(sf::Color::White);
    promotionMenuBackground.setOutlineThickness(3.f);
    promotionMenuBackground.setPosition(200.f, 340.f); // Разместим ровно по центру доски 800х800

    font.loadFromFile("Textures/roboto.ttf");
    infoRestart.setFillColor(sf::Color::White);
    infoRestart.setOutlineThickness(-5.f);
    infoRestart.setOutlineColor(sf::Color::Black);
    infoRestart.setPosition(sf::Vector2f(850.f, 0.f));
    infoRestart.setSize(sf::Vector2f(180.f, 60.f));
    textRestart.setFont(font);
    textRestart.setString("Start Again");
    textRestart.setCharacterSize(28);
    textRestart.setFillColor(sf::Color::Blue);
    textRestart.setPosition(infoRestart.getPosition().x + 35.f, infoRestart.getPosition().y + 13.f);
    turn.setFont(font);
    turn.setCharacterSize(30);
    turn.setStyle(sf::Text::Regular);
    turn.setFillColor(sf::Color::White);
    turn.setPosition(880.f, 70.f);
    chance.setFont(font);
    chance.setCharacterSize(30);
    chance.setStyle(sf::Text::Regular);
    chance.setFillColor(sf::Color::White);
    chance.setPosition(turn.getPosition().x, turn.getPosition().y + 50.f);
    situation.setFont(font);
    situation.setCharacterSize(30);
    situation.setStyle(sf::Text::Regular);
    situation.setFillColor(sf::Color::White);
    situation.setPosition(chance.getPosition().x, chance.getPosition().y + 50.f);
    turn.setFont(font);
    chance.setFont(font);
    situation.setFont(font);
    textRestart.setFont(font);

    w_king = new King(1);
    whitePieces.push_back(w_king);
    w_queen = new Queen(1);
    whitePieces.push_back(w_queen);
    b_king = new King(0);
    blackPieces.push_back(b_king);
    b_queen = new Queen(0);
    blackPieces.push_back(b_queen);
    for (int i = 0; i < 8; i++)
    {
        b_pawn[i] = new Pawn(0);
        blackPieces.push_back(b_pawn[i]);
        w_pawn[i] = new Pawn(1);
        whitePieces.push_back(w_pawn[i]);
    }
    for (int i = 0; i < 2; i++)
    {
        w_bishop[i] = new Bishop(1);
        whitePieces.push_back(w_bishop[i]);
        w_rook[i] = new Rook(1);
        whitePieces.push_back(w_rook[i]);
        w_knight[i] = new Knight(1);
        whitePieces.push_back(w_knight[i]);
        b_bishop[i] = new Bishop(0);
        blackPieces.push_back(b_bishop[i]);
        b_rook[i] = new Rook(0);
        blackPieces.push_back(b_rook[i]);
        b_knight[i] = new Knight(0);
        blackPieces.push_back(b_knight[i]);
    }
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            cells[i][j].x = i;
            cells[i][j].y = j;
        }
    }
    Start(c1, c2);
}

void Game::Start(sf::Color c1, sf::Color c2)
{
    number_of_moves = 0;
    isOver = false;
    gameStatus = true;
    whiteTurn = 1;
    selected = false;
    selected_piece = NULL;

    // 1. Сначала полностью очищаем и настраиваем сетку клеток
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            cells[i][j].x = i;
            cells[i][j].y = j;
            cells[i][j].square.setPosition(sf::Vector2f(j * 100.0f, i * 100.0f));
            cells[i][j].square.setSize(sf::Vector2f(100.f, 100.f));
            cells[i][j].square.setFillColor((i + j) % 2 ? c2 : c1);
            
            cells[i][j].occupied_color = 0;
            cells[i][j].occupied_value = 0;
        }
    }

    // 2. Инициализируем ЧЕРНЫЕ пешки (Строка 1)
    for (int i = 0; i < 8; i++)
    {
        b_pawn[i]->x = 1; 
        b_pawn[i]->y = i;
        b_pawn[i]->occupied_value = -3;
        b_pawn[i]->piece.setPosition(b_pawn[i]->y * 100.f + 50.f, b_pawn[i]->x * 100.f + 50.f);
        b_pawn[i]->piece.setOrigin(sf::Vector2f(b_pawn[i]->piece.getTexture()->getSize().x / 2, b_pawn[i]->piece.getTexture()->getSize().y / 2));
        b_pawn[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));

        cells[1][i].occupied_value = -3;
        cells[1][i].occupied_color = -1; // Черный цвет
    }

    // 3. Инициализируем БЕЛЫЕ пешки (Строка 6)
    for (int i = 0; i < 8; i++)
    {
        w_pawn[i]->x = 6; 
        w_pawn[i]->y = i;
        w_pawn[i]->occupied_value = 3;
        w_pawn[i]->piece.setPosition(w_pawn[i]->y * 100.f + 50.f, w_pawn[i]->x * 100.f + 50.f);
        w_pawn[i]->piece.setOrigin(sf::Vector2f(w_pawn[i]->piece.getTexture()->getSize().x / 2, w_pawn[i]->piece.getTexture()->getSize().y / 2));
        w_pawn[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));

        cells[6][i].occupied_value = 3;
        cells[6][i].occupied_color = 1; // Белый цвет
    }

    // 4. Позиции тяжелых фигур (Логические координаты объектов)
    b_bishop[0]->x = 0; b_bishop[0]->y = 2;
    b_bishop[1]->x = 0; b_bishop[1]->y = 5;
    b_rook[0]->x = 0;   b_rook[0]->y = 0;
    b_rook[1]->x = 0;   b_rook[1]->y = 7;
    b_knight[0]->x = 0; b_knight[0]->y = 1;
    b_knight[1]->x = 0; b_knight[1]->y = 6;

    w_bishop[0]->x = 7; w_bishop[0]->y = 2;
    w_bishop[1]->x = 7; w_bishop[1]->y = 5;
    w_rook[0]->x = 7;   w_rook[0]->y = 0;
    w_rook[1]->x = 7;   w_rook[1]->y = 7;
    w_knight[0]->x = 7; w_knight[0]->y = 1;
    w_knight[1]->x = 7; w_knight[1]->y = 6;

    w_king->x = 7;   w_king->y = 4;
    w_queen->x = 7;  w_queen->y = 3;
    b_king->x = 0;   b_king->y = 4;
    b_queen->x = 0;  b_queen->y = 3;

    // Настройка спрайтов тяжелых фигур
    for (int i = 0; i < 2; i++)
    {
        b_bishop[i]->piece.setPosition(100.0f * b_bishop[i]->y + 50.f, 100.0f * b_bishop[i]->x + 50.f);
        b_knight[i]->piece.setPosition(100.0f * b_knight[i]->y + 50.f, 100.0f * b_knight[i]->x + 50.f);
        b_rook[i]->piece.setPosition(100.0f * b_rook[i]->y + 50.f, 100.0f * b_rook[i]->x + 50.f);
        
        b_bishop[i]->piece.setOrigin(sf::Vector2f(b_bishop[i]->piece.getTexture()->getSize().x / 2, b_bishop[i]->piece.getTexture()->getSize().y / 2));
        b_bishop[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        b_rook[i]->piece.setOrigin(sf::Vector2f(b_rook[0]->piece.getTexture()->getSize().x / 2, b_rook[0]->piece.getTexture()->getSize().y / 2));
        b_rook[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        b_knight[i]->piece.setOrigin(sf::Vector2f(b_knight[i]->piece.getTexture()->getSize().x / 2, b_knight[i]->piece.getTexture()->getSize().y / 2));
        b_knight[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));

        w_bishop[i]->piece.setPosition(100.0f * w_bishop[i]->y + 50.f, 100.0f * w_bishop[i]->x + 50.f);
        w_knight[i]->piece.setPosition(100.0f * w_knight[i]->y + 50.f, 100.0f * w_knight[i]->x + 50.f);
        w_rook[i]->piece.setPosition(100.0f * w_rook[i]->y + 50.f, 100.0f * w_rook[i]->x + 50.f);
        
        w_bishop[i]->piece.setOrigin(sf::Vector2f(w_bishop[i]->piece.getTexture()->getSize().x / 2, w_bishop[i]->piece.getTexture()->getSize().y / 2));
        w_bishop[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        w_rook[i]->piece.setOrigin(sf::Vector2f(w_rook[i]->piece.getTexture()->getSize().x / 2, w_rook[i]->piece.getTexture()->getSize().y / 2));
        w_rook[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
        w_knight[i]->piece.setOrigin(sf::Vector2f(w_knight[i]->piece.getTexture()->getSize().x / 2, w_knight[i]->piece.getTexture()->getSize().y / 2));
        w_knight[i]->piece.setScale(sf::Vector2f(0.375f, 0.375f));
    }

    // Заполнение матрицы клеток для тяжелых фигур
    for (int j = 0; j < 8; j++) {
        cells[0][j].occupied_color = -1; // Черный ряд
        cells[7][j].occupied_color = 1;  // Белый ряд
    }

    cells[0][0].occupied_value = 1;  cells[0][7].occupied_value = 1; 
    cells[7][0].occupied_value = 1;  cells[7][7].occupied_value = 1; 
    cells[0][1].occupied_value = -1; cells[0][6].occupied_value = -1; 
    cells[7][1].occupied_value = -1; cells[7][6].occupied_value = -1; 
    cells[0][2].occupied_value = -2; cells[0][5].occupied_value = -2; 
    cells[7][2].occupied_value = -2; cells[7][5].occupied_value = -2; 
    cells[0][3].occupied_value = 2;  cells[7][3].occupied_value = 2;  
    cells[0][4].occupied_value = 3;  cells[7][4].occupied_value = 3;  

    SetRightSideofWindow();
}

void Game::SetRightSideofWindow()
{
    // 1. Обязательно привязываем шрифт класса Game к текстам перед их обновлением
    turn.setFont(font);
    chance.setFont(font);

    // 2. Настраиваем внешний вид (размер и цвет), если они не настроены в другом месте
    turn.setCharacterSize(24);
    turn.setFillColor(sf::Color::White);
    turn.setPosition(830.f, 100.f); // Координаты на правой панели

    chance.setCharacterSize(24);
    chance.setFillColor(sf::Color::White);
    chance.setPosition(830.f, 150.f); // Чуть ниже количества ходов

    // 3. Твоя стандартная логика обновления строк
    turn.setString("Moves: " + std::to_string(number_of_moves / 2 + number_of_moves % 2));
    number_of_moves++;
    
    if (whiteTurn == 0 && !isOver)
        chance.setString("Black's Turn");
    else if (whiteTurn == 1 && !isOver)
        chance.setString("White's Turn");
        
    // Примечание: Отрисовка этих текстов (window.draw(turn) и window.draw(chance)) 
    // должна происходить внутри твоей главной функции Game::draw(sf::RenderWindow& window),
    // которая вызывается в игровом цикле main.cpp!
}

void Game::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    target.clear();
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            target.draw(cells[i][j].square);
        }
    }
    target.draw(infoRestart);
    target.draw(textRestart);
    target.draw(turn);
    target.draw(situation);
    if(isOver == false)
        target.draw(chance);
    for (int i = 0; i < moves.size(); i++)
    {
        target.draw(moves[i].square);
    }

    if ((selected_piece != NULL))
    {
        for (int i = 0; i < newmoves.size(); i++)
        {
            target.draw(newmoves[i]);
        }
    }
    for (int i = 0; i < whitePieces.size(); i++)
    {
        if (whitePieces[i]->isAlive)
        {
            target.draw(whitePieces[i]->piece);
        }
        // if(!whitePieces[i]->isAlive){
        //      if(!w_king->isAlive){
        //         sleep(3);
        //         exit(0);
        //      }
        // }
    }
    for (int i = 0; i < blackPieces.size(); i++)
    {
        if (blackPieces[i]->isAlive)
        {
            target.draw(blackPieces[i]->piece);
        }
        // if(!blackPieces[i]->isAlive){
        //      if(!b_king->isAlive){
        //         sleep(3);
        //         exit(0);
        //      }
        // }
    }
    // Если пешка дошла до края — рисуем поверх доски модальное окно выбора фигуры
    if (isPromoting)
    {
        target.draw(promotionMenuBackground);

        // Чтобы показать игроку, что он выбирает, временно возьмем спрайты существующих фигур
        // Для примера используем белые или черные фигуры в зависимости от того, чей ход
        // (Они отрисуются прямо внутри нашего окошка друг за другом)
        int color = (whiteTurn == 1) ? 1 : 0; 
        
        // Временно сдвинем спрайты четырех фигур в наше окошко и нарисуем их
        if (color == 1) {
            w_queen->piece.setPosition(250.f, 400.f);  target.draw(w_queen->piece);
            w_rook[0]->piece.setPosition(350.f, 400.f); target.draw(w_rook[0]->piece);
            w_bishop[0]->piece.setPosition(450.f, 400.f); target.draw(w_bishop[0]->piece);
            w_knight[0]->piece.setPosition(550.f, 400.f); target.draw(w_knight[0]->piece);
        } else {
            b_queen->piece.setPosition(250.f, 400.f);  target.draw(b_queen->piece);
            b_rook[0]->piece.setPosition(350.f, 400.f); target.draw(b_rook[0]->piece);
            b_bishop[0]->piece.setPosition(450.f, 400.f); target.draw(b_bishop[0]->piece);
            b_knight[0]->piece.setPosition(550.f, 400.f); target.draw(b_knight[0]->piece);
        }
    }

    
}

void Game::gameOver()
{
    isOver = true;
    if (whiteTurn == 0)
        situation.setString("CHECKMATE! \n White Won!!");
    else
        situation.setString("CHECKMATE! \n Black Won!!");
}

void Game::DrawPossibleMoves()
{
    if (selected_piece == NULL)
        return;

    newmoves.clear();

    // 1. Рисуем только те ходы, которые одобрила симуляция шаха и сохранила в вектор moves
    for (size_t i = 0; i < moves.size(); i++)
    {
        sf::RectangleShape tmp;
        tmp.setPosition(sf::Vector2f(moves[i].y * 100.f, moves[i].x * 100.f));
        tmp.setSize(sf::Vector2f(100.f, 100.f));
        tmp.setFillColor(sf::Color(0x66b4cc50)); // Твой полупрозрачный цвет ходов
        newmoves.push_back(tmp);
    }

    // 2. Обводка выбранной фигуры красной рамкой
    sf::RectangleShape tmp;
    tmp.setPosition(sf::Vector2f(selected_piece->y * 100.f, selected_piece->x * 100.f));
    tmp.setSize(sf::Vector2f(100.f, 100.f));
    tmp.setFillColor(sf::Color::Transparent);
    tmp.setOutlineColor(sf::Color::Red);
    tmp.setOutlineThickness(-3.f);
    newmoves.push_back(tmp);
}

bool Game::SelectPiece(Square Cells[][8], int x, int y)
{
    if (Cells[x][y].occupied_color == 0) {
        selected_piece = NULL;
        return false;
    }
    
    if ((Cells[x][y].occupied_color == 1 && whiteTurn == 0) || 
        (Cells[x][y].occupied_color == -1 && whiteTurn == 1)) {
        selected_piece = NULL;
        return false;
    }

    selected = false;
    selected_piece = NULL;

    if (whiteTurn == 1) {
        for (size_t i = 0; i < whitePieces.size(); i++) {
            if (whitePieces[i]->isAlive && whitePieces[i]->x == x && whitePieces[i]->y == y) {
                selected_piece = whitePieces[i];
                selected = true;
                break;
            }
        }
    } else {
        for (size_t i = 0; i < blackPieces.size(); i++) {
            if (blackPieces[i]->isAlive && blackPieces[i]->x == x && blackPieces[i]->y == y) {
                selected_piece = blackPieces[i];
                selected = true;
                break;
            }
        }
    }

    if (selected && selected_piece != NULL) 
    {
        // Получаем сырые ходы от фигуры
        std::vector<Square> rawMoves = selected_piece->getMoves(Cells, x, y);
        moves.clear(); 

        King* currentKing = (whiteTurn == 1) ? w_king : b_king;

        for (size_t i = 0; i < rawMoves.size(); i++) 
        {
            int targetX = rawMoves[i].x; 
            int targetY = rawMoves[i].y;

            Square tempCells[8][8];
            for (int r = 0; r < 8; r++) {
                for (int c = 0; c < 8; c++) {
                    tempCells[r][c].occupied_color = Cells[r][c].occupied_color;
                    tempCells[r][c].occupied_value = Cells[r][c].occupied_value;
                    tempCells[r][c].x = Cells[r][c].x;
                    tempCells[r][c].y = Cells[r][c].y;
                }
            }

            // Симулируем ход в виртуальной матрице
            tempCells[targetX][targetY].occupied_value = tempCells[x][y].occupied_value;
            tempCells[targetX][targetY].occupied_color = tempCells[x][y].occupied_color;
            tempCells[x][y].occupied_value = 0;
            tempCells[x][y].occupied_color = 0;

            int kingX = currentKing->x;
            int kingY = currentKing->y;
            
            // Если ходит сам король, обновляем его виртуальные координаты для проверки шаха
            if (selected_piece == w_king || selected_piece == b_king) {
                kingX = targetX;
                kingY = targetY;
            }

            if (!currentKing->isCheck(tempCells, kingX, kingY)) {
                moves.push_back(Cells[targetX][targetY]);
            }
        }

        DrawPossibleMoves();
        return true;
    }

    return false;
}

bool Game::getSelected()
{
    return selected;
}

void Game::moveSelected(Square Cells[][8], int x, int y)
{
    std::cout << "Вызвана moveSelected для мишени: " << x << ", " << y << std::endl;

    if (selected_piece == NULL) return;

    bool valid = false;

    // Проверяем только по вектору moves (логические координаты), 
    // а не по newmoves (пиксельные прямоугольники с рамкой внутри)
    for (size_t i = 0; i < moves.size(); i++)
    {
        if (moves[i].x == x && moves[i].y == y)
        {
            valid = true;
            break;
        }
    }

    if (!valid) return;

    // СВЕРЯЕМ ХОД С НАШИМ ОТФИЛЬТРОВАННЫМ ВЕКТОРОМ КРУЖОЧКОВ NEWMOVES
    for (size_t i = 0; i < newmoves.size(); i++)
    {
        int validX = (int)(newmoves[i].getPosition().y / 100);
        int validY = (int)(newmoves[i].getPosition().x / 100);

        if (x == validX && y == validY)
        {
            valid = true;
            break;
        }
    }

    if (valid)
    {
        int a = selected_piece->x, b = selected_piece->y; // Сохраняем старые координаты фигуры

        // ============================================================================
        // ЛОГИКА АВТОМАТИЧЕСКОГО ПЕРЕМЕЩЕНИЯ ЛАДЬИ И КОРОЛЯ ПРИ РОКИРОВКЕ
        // ============================================================================
        if (selected_piece->occupied_value != -3 && abs(selected_piece->occupied_value) == 3 && abs(b - y) == 2)
        {
            int row = selected_piece->x; 
            
            if (y == 6) {
                selected_piece->y = 6; 
                for (size_t i = 0; i < (whiteTurn ? whitePieces.size() : blackPieces.size()); i++) {
                    auto p = whiteTurn ? whitePieces[i] : blackPieces[i];
                    if (p->isAlive && p->occupied_value == 1 && p->x == row && p->y == 7) {
                        p->y = 5;
                        p->piece.setPosition(sf::Vector2f(100.f * 5 + 50.f, 100.f * row + 50.f));
                        Cells[row][5].occupied_value = 1;
                        Cells[row][5].occupied_color = Cells[row][7].occupied_color;
                        Cells[row][7].occupied_value = 0;
                        Cells[row][7].occupied_color = 0;
                        p->hasMoved = true;
                        break;
                    }
                }
            }
            else if (y == 2) {
                selected_piece->y = 2;
                for (size_t i = 0; i < (whiteTurn ? whitePieces.size() : blackPieces.size()); i++) {
                    auto p = whiteTurn ? whitePieces[i] : blackPieces[i];
                    if (p->isAlive && p->occupied_value == 1 && p->x == row && p->y == 0) {
                        p->y = 3;
                        p->piece.setPosition(sf::Vector2f(100.f * 3 + 50.f, 100.f * row + 50.f));
                        Cells[row][3].occupied_value = 1;
                        Cells[row][3].occupied_color = Cells[row][0].occupied_color;
                        Cells[row][0].occupied_value = 0;
                        Cells[row][0].occupied_color = 0;
                        p->hasMoved = true;
                        break;
                    }
                }
            }
            Cells[row][4].occupied_value = 0;
            Cells[row][4].occupied_color = 0;
        }
        
        // ============================================================================
        // ЛОГИКА ВЗЯТИЯ НА ПРОХОДЕ (EN PASSANT)
        // ============================================================================
        if (abs(selected_piece->occupied_value) == 3 && y != b && Cells[x][y].occupied_color == 0) // ИСПРАВЛЕНО НА abs == 3 для пешек обоих цветов
        {
            int enemyX = a;
            int enemyY = y;

            if (whiteTurn == 1) {
                for (size_t i = 0; i < blackPieces.size(); i++) {
                    if (blackPieces[i]->x == enemyX && blackPieces[i]->y == enemyY) {
                        blackPieces[i]->isAlive = false;
                        break;
                    }
                }
            } else {
                for (size_t i = 0; i < whitePieces.size(); i++) {
                    if (whitePieces[i]->x == enemyX && whitePieces[i]->y == enemyY) {
                        whitePieces[i]->isAlive = false;
                        break;
                    }
                }
            }
            Cells[enemyX][enemyY].occupied_color = 0;
            Cells[enemyX][enemyY].occupied_value = 0;
        }

        // Стандартная рубка фигурой
        if (Cells[x][y].occupied_color != 0 && Cells[x][y].occupied_color != Cells[a][b].occupied_color)
        {
            if (Cells[x][y].occupied_color == 1) {
                for (size_t i = 0; i < whitePieces.size(); i++) {
                    if (whitePieces[i]->x == x && whitePieces[i]->y == y) {
                        whitePieces[i]->isAlive = false;
                    }
                }
            } else {
                for (size_t i = 0; i < blackPieces.size(); i++) {
                    if (blackPieces[i]->x == x && blackPieces[i]->y == y) {
                        blackPieces[i]->isAlive = false;
                    }
                }
            }
        }
        
        // Перемещаем фигуру графически и обновляем её внутренние координаты
        selected_piece->x = x;
        selected_piece->y = y;
        selected_piece->piece.setPosition(y * 100.f + 50.f, x * 100.f + 50.f);

        // Перезапись состояния матрицы клеток на доске
        Cells[x][y].occupied_color = (whiteTurn == 1) ? 1 : -1;
        Cells[x][y].occupied_value = selected_piece->occupied_value;
        Cells[a][b].occupied_value = 0;
        Cells[a][b].occupied_color = 0;
        
        // Синхронизируем одиночные указатели
        if (whiteTurn)
        {
            if (w_king->x == a && w_king->y == b) { w_king->x = x; w_king->y = y; }
            else if (w_queen && w_queen->x == a && w_queen->y == b) { w_queen->x = x; w_queen->y = y; }
            else if (w_bishop[0] && w_bishop[0]->x == a && w_bishop[0]->y == b) { w_bishop[0]->x = x; w_bishop[0]->y = y; }
            else if (w_bishop[1] && w_bishop[1]->x == a && w_bishop[1]->y == b) { w_bishop[1]->x = x; w_bishop[1]->y = y; }
            else if (w_knight[0] && w_knight[0]->x == a && w_knight[0]->y == b) { w_knight[0]->x = x; w_knight[0]->y = y; }
            else if (w_knight[1] && w_knight[1]->x == a && w_knight[1]->y == b) { w_knight[1]->x = x; w_knight[1]->y = y; }
            else if (w_rook[0] && w_rook[0]->x == a && w_rook[0]->y == b) { w_rook[0]->x = x; w_rook[0]->y = y; }
            else if (w_rook[1] && w_rook[1]->x == a && w_rook[1]->y == b) { w_rook[1]->x = x; w_rook[1]->y = y; }
            else {
                for (int i = 0; i < 8; i++) {
                    if (w_pawn[i] && w_pawn[i]->x == a && w_pawn[i]->y == b) {
                        w_pawn[i]->x = x; w_pawn[i]->y = y;
                        break;
                    }
                }
            }
        }
        else
        {
            if (b_king->x == a && b_king->y == b) { b_king->x = x; b_king->y = y; }
            else if (b_queen && b_queen->x == a && b_queen->y == b) { b_queen->x = x; b_queen->y = y; }
            else if (b_bishop[0] && b_bishop[0]->x == a && b_bishop[0]->y == b) { b_bishop[0]->x = x; b_bishop[0]->y = y; }
            else if (b_bishop[1] && b_bishop[1]->x == a && b_bishop[1]->y == b) { b_bishop[1]->x = x; b_bishop[1]->y = y; }
            else if (b_knight[0] && b_knight[0]->x == a && b_knight[0]->y == b) { b_knight[0]->x = x; b_knight[0]->y = y; }
            else if (b_knight[1] && b_knight[1]->x == a && b_knight[1]->y == b) { b_knight[1]->x = x; b_knight[1]->y = y; }
            else if (b_rook[0] && b_rook[0]->x == a && b_rook[0]->y == b) { b_rook[0]->x = x; b_rook[0]->y = y; }
            else if (b_rook[1] && b_rook[1]->x == a && b_rook[1]->y == b) { b_rook[1]->x = x; b_rook[1]->y = y; }
            else {
                for (int i = 0; i < 8; i++) {
                    if (b_pawn[i] && b_pawn[i]->x == a && b_pawn[i]->y == b) {
                        b_pawn[i]->x = x; b_pawn[i]->y = y;
                        break;
                    }
                }
            }
        }

        // Проверка на превращение пешки
        // Проверяем строго пешку. В Square.h четко написано: -3 if Pawn
        if (selected_piece->occupied_value == -3) 
        {
            if ((whiteTurn == 1 && x == 0) || (whiteTurn == 0 && x == 7))
            {
                isPromoting = true;
                promotionX = x;
                promotionY = y;
                newmoves.clear();
                moves.clear();
                return; 
            }
        }

        selected_piece->hasMoved = true; 
        whiteTurn = !whiteTurn;
        SetRightSideofWindow();
    }

    if (!w_king->isAlive || !b_king->isAlive)
    {
        gameOver();
    }

    // Очищаем состояние выбора, ТЕПЕРЬ СТРОГО ОДИН РАЗ В КОНЦЕ ХОДА
    selected_piece = NULL;
    selected = false;
    newmoves.clear();
    moves.clear();
}

void Game::executePromotion(int choice)
{
    // 1. Убиваем старую пешку в векторе
    if (whiteTurn == 1) {
        for (size_t i = 0; i < whitePieces.size(); i++) {
            if (whitePieces[i]->x == promotionX && whitePieces[i]->y == promotionY) {
                whitePieces[i]->isAlive = false;
                break;
            }
        }
        // Зануляем её в массиве пешек для безопасности
        for (int i = 0; i < 8; i++) {
            if (w_pawn[i] && w_pawn[i]->x == promotionX && w_pawn[i]->y == promotionY) {
                w_pawn[i] = nullptr;
                break;
            }
        }
    } else {
        for (size_t i = 0; i < blackPieces.size(); i++) {
            if (blackPieces[i]->x == promotionX && blackPieces[i]->y == promotionY) {
                blackPieces[i]->isAlive = false;
                break;
            }
        }
        for (int i = 0; i < 8; i++) {
            if (b_pawn[i] && b_pawn[i]->x == promotionX && b_pawn[i]->y == promotionY) {
                b_pawn[i] = nullptr;
                break;
            }
        }
    }

    Pieces* newPiece = nullptr;
    int newValue = 2;

    if (choice == 1) {
        newPiece = new Rook(whiteTurn);
        newValue = 1;
    } else if (choice == 2) {
        newPiece = new Bishop(whiteTurn);
        newValue = -2;
    } else if (choice == 3) {
        newPiece = new Knight(whiteTurn);
        newValue = -1;
    } else {
        newPiece = new Queen(whiteTurn);
        newValue = 2;
    }

    newPiece->x = promotionX;
    newPiece->y = promotionY;
    newPiece->piece.setPosition(sf::Vector2f(100.f * promotionY + 50.f, 100.f * promotionX + 50.f));
    newPiece->piece.setOrigin(sf::Vector2f(newPiece->piece.getTexture()->getSize().x / 2, newPiece->piece.getTexture()->getSize().y / 2));
    newPiece->piece.setScale(sf::Vector2f(0.375f, 0.375f));

    // Добавляем новую фигуру в общий полиморфный вектор
    if (whiteTurn == 1) {
        whitePieces.push_back(newPiece);
        if (choice == 4) w_queen = (Queen*)newPiece; // Если превратили в ферзя, обновим одиночный указатель
    } else {
        blackPieces.push_back(newPiece);
        if (choice == 4) b_queen = (Queen*)newPiece;
    }

    // Обновляем клетки
    cells[promotionX][promotionY].occupied_value = newValue;
    cells[promotionX][promotionY].occupied_color = (whiteTurn == 1) ? 1 : -1;

    isPromoting = false;
    selected_piece = nullptr;
    selected = false;

    // Возвращаем интерфейсные заготовки обратно на свои места за экраном
    if (whiteTurn == 1) {
        if (w_queen) w_queen->piece.setPosition(100.f * w_queen->y + 50.f, 100.f * w_queen->x + 50.f);
        if (w_rook[0]) w_rook[0]->piece.setPosition(100.f * w_rook[0]->y + 50.f, 100.f * w_rook[0]->x + 50.f);
        if (w_bishop[0]) w_bishop[0]->piece.setPosition(100.f * w_bishop[0]->y + 50.f, 100.f * w_bishop[0]->x + 50.f);
        if (w_knight[0]) w_knight[0]->piece.setPosition(100.f * w_knight[0]->y + 50.f, 100.f * w_knight[0]->x + 50.f);
    } else {
        if (b_queen) b_queen->piece.setPosition(100.f * b_queen->y + 50.f, 100.f * b_queen->x + 50.f);
        if (b_rook[0]) b_rook[0]->piece.setPosition(100.f * b_rook[0]->y + 50.f, 100.f * b_rook[0]->x + 50.f);
        if (b_bishop[0]) b_bishop[0]->piece.setPosition(100.f * b_bishop[0]->y + 50.f, 100.f * b_bishop[0]->x + 50.f);
        if (b_knight[0]) b_knight[0]->piece.setPosition(100.f * b_knight[0]->y + 50.f, 100.f * b_knight[0]->x + 50.f);
    }

    whiteTurn = !whiteTurn;
    SetRightSideofWindow();
}

bool Game::isCheckmate(bool checkWhite)
{
    std::vector<Pieces*>& pieces = checkWhite ? whitePieces : blackPieces;
    King* king = checkWhite ? w_king : b_king;

    for (size_t i = 0; i < pieces.size(); i++)
    {
        if (!pieces[i]->isAlive) continue;

        std::vector<Square> raw = pieces[i]->getMoves(cells, pieces[i]->x, pieces[i]->y);

        for (size_t j = 0; j < raw.size(); j++)
        {
            int tx = raw[j].x, ty = raw[j].y;

            // Копируем доску
            Square temp[8][8];
            for (int r = 0; r < 8; r++)
                for (int c = 0; c < 8; c++)
                    temp[r][c] = cells[r][c];

            temp[tx][ty].occupied_value = temp[pieces[i]->x][pieces[i]->y].occupied_value;
            temp[tx][ty].occupied_color = temp[pieces[i]->x][pieces[i]->y].occupied_color;
            temp[pieces[i]->x][pieces[i]->y].occupied_value = 0;
            temp[pieces[i]->x][pieces[i]->y].occupied_color = 0;

            int kx = king->x, ky = king->y;
            if (pieces[i] == king) { kx = tx; ky = ty; }

            // Если хоть один ход спасает от шаха — мата нет
            if (!king->isCheck(temp, kx, ky))
                return false;
        }
    }
    return true; // Ни одного легального хода — МАТ
}