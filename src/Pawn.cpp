#include <iostream>
#include "Game.h"
#include "Pieces.h"
#include "Pawn.h"

Pawn::Pawn(int color)
{
    isWhite = color;
    isAlive = true;
    blackPawn.loadFromFile("Textures/b_pawn.png");
    whitePawn.loadFromFile("Textures/w_pawn.png");
    x = (color == 0) ? 1 : 6;
    piece.setTexture((color == 0) ? blackPawn : whitePawn);
    
    // ИСПРАВЛЕНИЕ: Белая пешка = 3, Черная пешка = -3 (убираем одинаковые значения!)
    occupied_value = (color == 0) ? -6 : 6; 
}

std::vector<Square> Pawn::getMoves(Square cells[][8], int x, int y)
{
    possibleMoves.clear();
    
    // --- ЧЕРНЫЕ ПЕШКИ (Идут сверху вниз: x увеличивается) ---
    if (!isWhite)
    {
        bool oneStepFree = false;
        // Ход на 1 клетку вперед (x + 1)
        if (x + 1 < 8 && cells[x + 1][y].occupied_color == 0) {
            possibleMoves.push_back(cells[x + 1][y]);
            oneStepFree = true;
        }
        
        // Ход на 2 клетки вперед со стартовой позиции (строка 1)
        if (x == 1 && oneStepFree) {
            if (cells[x + 2][y].occupied_color == 0)
                possibleMoves.push_back(cells[x + 2][y]);
        }
            
        // Взятие по диагонали (вниз-влево и вниз-вправо)
        if (x + 1 < 8 && y - 1 >= 0 && cells[x + 1][y - 1].occupied_color == 1)
            possibleMoves.push_back(cells[x + 1][y - 1]);
        if (x + 1 < 8 && y + 1 < 8 && cells[x + 1][y + 1].occupied_color == 1)
            possibleMoves.push_back(cells[x + 1][y + 1]);
    }
    
    // --- БЕЛЫЕ ПЕШКИ (Идут снизу вверх: x уменьшается) ---
    if (isWhite)
    {
        bool oneStepFree = false;
        // Ход на 1 клетку вперед (x - 1)
        if (x - 1 >= 0 && cells[x - 1][y].occupied_color == 0) {
            possibleMoves.push_back(cells[x - 1][y]);
            oneStepFree = true;
        }
        
        // Ход на 2 клетки вперед со стартовой позиции (строка 6)
        if (x == 6 && oneStepFree) {
            if (cells[x - 2][y].occupied_color == 0)
                possibleMoves.push_back(cells[x - 2][y]);
        }
            
        // Взятие по диагонали (вверх-влево и вверх-вправо)
        if (x - 1 >= 0 && y - 1 >= 0 && cells[x - 1][y - 1].occupied_color == -1)
            possibleMoves.push_back(cells[x - 1][y - 1]);
        if (x - 1 >= 0 && y + 1 < 8 && cells[x - 1][y + 1].occupied_color == -1)
            possibleMoves.push_back(cells[x - 1][y + 1]);
    }

    return possibleMoves;
}