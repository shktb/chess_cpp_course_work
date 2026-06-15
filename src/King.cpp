#include <iostream>
#include <vector>
#include "Square.h"
#include "Pieces.h"
#include "King.h"
using namespace std;

King::King(int color)
{
    isWhite = color;
    isAlive = true;
    blackKing.loadFromFile("Textures/b_king.png");
    whiteKing.loadFromFile("Textures/w_king.png");
    piece.setTexture((color == 0) ? blackKing : whiteKing);
    x = (color == 0) ? 0 : 7;
    y = 4;
    occupied_value = 5;
    piece.setPosition(y * 100.0f + 50.f, x * 100.f + 50.f);
    piece.setOrigin(sf::Vector2f(piece.getTexture()->getSize().x / 2, piece.getTexture()->getSize().y / 2));
    piece.setScale(sf::Vector2f(0.375f, 0.375f));
}
vector<Square> King::getMoves(Square Cells[][8], int x, int y)
{
    possibleMoves.clear();
    int dx[] = {1, 1, 1, -1, -1, -1, 0, 0}; 
    int dy[] = {1, -1, 0, -1, 1, 0, -1, 1}; 
    
    // 1. Обычные ходы короля
    for (int i = 0; i < 8; i++)
    {
        if (x + dx[i] > 7 || x + dx[i] < 0) continue;
        if (y + dy[i] > 7 || y + dy[i] < 0) continue;
        if (Cells[x + dx[i]][y + dy[i]].occupied_color == Cells[x][y].occupied_color) continue;
        
        possibleMoves.push_back(Cells[x + dx[i]][y + dy[i]]);
    }

    // 2. ЛОГИКА РОКИРОВКИ (Castling)
    if (!this->hasMoved && !isCheck(Cells, x, y)) 
    {
        int currentRow = this->x; // Берем строго текущую строку короля

        // Короткая рокировка (Вправо, в сторону y = 7)
        if (Cells[currentRow][5].occupied_color == 0 && Cells[currentRow][6].occupied_color == 0)
        {
            // Используем abs(), так как ладья может быть и 1, и -1 в зависимости от твоей архитектуры
            if (abs(Cells[currentRow][7].occupied_value) == 1 && Cells[currentRow][7].occupied_color == Cells[currentRow][y].occupied_color)
            {
                if (!isCheck(Cells, currentRow, 5) && !isCheck(Cells, currentRow, 6)) {
                    possibleMoves.push_back(Cells[currentRow][6]);
                }
            }
        }

        // Длинная рокировка (Влево, в сторону y = 0)
        if (Cells[currentRow][1].occupied_color == 0 && Cells[currentRow][2].occupied_color == 0 && Cells[currentRow][3].occupied_color == 0)
        {
            if (abs(Cells[currentRow][0].occupied_value) == 1 && Cells[currentRow][0].occupied_color == Cells[currentRow][y].occupied_color)
            {
                if (!isCheck(Cells, currentRow, 3) && !isCheck(Cells, currentRow, 2)) {
                    possibleMoves.push_back(Cells[currentRow][2]);
                }
            }
        }
    }

    return possibleMoves;
}

bool King::isCheck(Square Cells[][8], int x, int y)
{
    // ОПРЕДЕЛЯЕМ ЦВЕТ ТЕКУЩЕГО КОРОЛЯ
    int kingColor = (this->isWhite == 1) ? 1 : -1;

    // --- 1. ПРОВЕРКА ПО ВЕРТИКАЛЯМ И ГОРИЗОНТАЛЯМ (Ладьи и Ферзи) ---
    // Нападать могут только вражеская Ладья (1) или Ферзь (2)
    int r = x + 1;
    while (r < 8) {
        if (Cells[r][y].occupied_color != 0) {
            if (Cells[r][y].occupied_color != kingColor) {
                int val = Cells[r][y].occupied_value;
                if (val == 1 || val == 2) return true; 
            }
            break;
        }
        r++;
    }
    r = x - 1;
    while (r >= 0) {
        if (Cells[r][y].occupied_color != 0) {
            if (Cells[r][y].occupied_color != kingColor) {
                int val = Cells[r][y].occupied_value;
                if (val == 1 || val == 2) return true;
            }
            break;
        }
        r--;
    }
    r = y + 1;
    while (r < 8) {
        if (Cells[x][r].occupied_color != 0) {
            if (Cells[x][r].occupied_color != kingColor) {
                int val = Cells[x][r].occupied_value;
                if (val == 1 || val == 2) return true;
            }
            break;
        }
        r++;
    }
    r = y - 1;
    while (r >= 0) {
        if (Cells[x][r].occupied_color != 0) {
            if (Cells[x][r].occupied_color != kingColor) {
                int val = Cells[x][r].occupied_value;
                if (val == 1 || val == 2) return true;
            }
            break;
        }
        r--;
    }

    // --- 2. ПРОВЕРКА ПО ДИАГОНАЛЯМ (Слоны и Ферзи) ---
    // Нападать могут только вражеский Слон (-2) или Ферзь (2)
    int a = x + 1, b = y + 1;
    while (a < 8 && b < 8) {
        if (Cells[a][b].occupied_color != 0) {
            if (Cells[a][b].occupied_color != kingColor) {
                int val = Cells[a][b].occupied_value;
                if (val == 2 || val == -2) return true;
            }
            break; 
        }
        a++; b++;
    }
    a = x + 1; b = y - 1;
    while (a < 8 && b >= 0) {
        if (Cells[a][b].occupied_color != 0) {
            if (Cells[a][b].occupied_color != kingColor) {
                int val = Cells[a][b].occupied_value;
                if (val == 2 || val == -2) return true;
            }
            break;
        }
        a++; b--;
    }
    a = x - 1; b = y + 1;
    while (a >= 0 && b < 8) {
        if (Cells[a][b].occupied_color != 0) {
            if (Cells[a][b].occupied_color != kingColor) {
                int val = Cells[a][b].occupied_value;
                if (val == 2 || val == -2) return true;
            }
            break;
        }
        a--; b++;
    }
    a = x - 1; b = y - 1; 
    while (a >= 0 && b >= 0) {
        if (Cells[a][b].occupied_color != 0) {
            if (Cells[a][b].occupied_color != kingColor) {
                int val = Cells[a][b].occupied_value;
                if (val == 2 || val == -2) return true;
            }
            break;
        }
        a--; b--;
    }

    // --- 3. ПРОВЕРКА НАПАДЕНИЯ ВРАЖЕСКОГО КОРОЛЯ (Король = 3) ---
    int kx[] = {0, 0, 1, 1, 1, -1, -1, -1};
    int ky[] = {1, -1, 1, -1, 0, 0, -1, 1};
    for (int i = 0; i < 8; i++) {
        int nx = x + kx[i];
        int ny = y + ky[i];
        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
            if (Cells[nx][ny].occupied_color != kingColor && Cells[nx][ny].occupied_value == 3)
                return true;
        }
    }

    // --- 4. ПРОВЕРКА НАПАДЕНИЯ КОНЯ (Конь = -1) ---
    int xa[] = {2, 2, -2, -2, 1, 1, -1, -1}; 
    int ya[] = {1, -1, 1, -1, 2, -2, 2, -2}; 
    for (int i = 0; i < 8; i++) {
        int nx = x + xa[i];
        int ny = y + ya[i];
        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
            if (Cells[nx][ny].occupied_color != kingColor && Cells[nx][ny].occupied_value == -1) 
                return true;
        }
    }

    // --- 5. ПРОВЕРКА НАПАДЕНИЯ ПЕШЕК ---
    if (kingColor == 1) // Белый король — атакуют ЧЁРНЫЕ пешки, которые идут вниз (x+1)
    {
        if (x + 1 < 8 && y - 1 >= 0 && Cells[x+1][y-1].occupied_color == -1 && Cells[x+1][y-1].occupied_value == -6)
            return true;
        if (x + 1 < 8 && y + 1 < 8 && Cells[x+1][y+1].occupied_color == -1 && Cells[x+1][y+1].occupied_value == -6)
            return true;
    }
    else if (kingColor == -1) // Чёрный король — атакуют БЕЛЫЕ пешки, которые идут вверх (x-1)
    {
        if (x - 1 >= 0 && y - 1 >= 0 && Cells[x-1][y-1].occupied_color == 1 && Cells[x-1][y-1].occupied_value == 6)
            return true;
        if (x - 1 >= 0 && y + 1 < 8 && Cells[x-1][y+1].occupied_color == 1 && Cells[x-1][y+1].occupied_value == 6)
            return true;
    }

    return false;
}