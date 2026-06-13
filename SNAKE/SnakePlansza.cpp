#include "SnakePlansza.h"
#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>

SnakePlansza::SnakePlansza(int szerokosc, int wysokosc, TrybGry tryb) {
    liczba_wierszy = wysokosc;
    liczba_kolumn = szerokosc;

    for (int wiersz = 0; wiersz<liczba_wierszy; wiersz++) {
        for (int kolumna = 0; kolumna<liczba_kolumn; kolumna++) {
            board[wiersz][kolumna].hasFood = false;
            board[wiersz][kolumna].isDanger = false;
        }
    }

    for (int wiersz = 0; wiersz<liczba_wierszy; wiersz++) {
        for (int kolumna = 0; kolumna<liczba_kolumn; kolumna++) {
            board[wiersz][0].isDanger = true;
            board[0][kolumna].isDanger = true;
            board[liczba_wierszy-1][kolumna].isDanger = true;
            board[wiersz][liczba_kolumn-1].isDanger = true;

        }
    }

    if (tryb == MALO) {
        int wiersz = rand() % liczba_wierszy;
        int kolumna = rand() % liczba_kolumn;
        while (wiersz == 0 || kolumna == 0 || wiersz >= liczba_wierszy - 1 || kolumna >= liczba_kolumn - 1 || board[wiersz][kolumna].isDanger == true) {
            wiersz = rand() % liczba_wierszy;
            kolumna = rand() % liczba_kolumn;
        }
        board[wiersz][kolumna].hasFood = true;

    } else if (tryb == SREDNIO) {
        for (int i = 0; i < 2; i++) {
            int wiersz = rand() % liczba_wierszy;
            int kolumna = rand() % liczba_kolumn;
            while (wiersz == 0 || kolumna == 0 || wiersz >= liczba_wierszy - 1 || kolumna >= liczba_kolumn - 1 || board[wiersz][kolumna].hasFood == true || board[wiersz][kolumna].isDanger == true) {
                wiersz = rand() % liczba_wierszy;
                kolumna = rand() % liczba_kolumn;
            }
            board[wiersz][kolumna].hasFood = true;
        }

    } else if (tryb == DUZO) {
        for (int i = 0; i < 3; i++) {
            int wiersz = rand() % liczba_wierszy;
            int kolumna = rand() % liczba_kolumn;
            while (wiersz == 0 || kolumna == 0 || wiersz >= liczba_wierszy - 1 || kolumna >= liczba_kolumn - 1 || board[wiersz][kolumna].hasFood == true || board[wiersz][kolumna].isDanger == true) {
                wiersz = rand() % liczba_wierszy;
                kolumna = rand() % liczba_kolumn;
            }
            board[wiersz][kolumna].hasFood = true;
        }
    }
}

int SnakePlansza::getBoardWidth() const {
    return liczba_kolumn;
}

int SnakePlansza::getBoardHeight() const {
    return liczba_wierszy;
}

bool SnakePlansza::czyFood(int wiersz, int kolumna) const {
    if (board[wiersz][kolumna].hasFood == true) {
        return true;
    } else {
        return false;
    }
}


bool SnakePlansza::czyDanger(int wiersz, int kolumna) const {
    if (board[wiersz][kolumna].isDanger == true) {
        return true;
    } else {
        return false;
    }
}

bool SnakePlansza::czyEmpty(int wiersz, int kolumna) const {
    if (board[wiersz][kolumna].hasFood == false && board[wiersz][kolumna].isDanger == false) {
        return true;
    } else {
        return false;
    }
}

void SnakePlansza::respawnFood(int wiersz, int kolumna) {
    if (board[wiersz][kolumna].hasFood == false) {
        board[wiersz][kolumna].hasFood = true;
    } else if (board[wiersz][kolumna].hasFood == true) {
        board[wiersz][kolumna].hasFood = false;
    }
}


void SnakePlansza::debug_display() const {
    for (int wiersz = 0; wiersz<liczba_wierszy; wiersz++) {
        for (int kolumna = 0; kolumna<liczba_kolumn; kolumna++) {
            if (board[wiersz][kolumna].isDanger == true) {
                std::cout << "[D]";

            } else if (board[wiersz][kolumna].hasFood == true){
                std::cout << "[F]";
            } else {
                std::cout << "[.]";
            }
        }
        std::cout << std::endl;
    }
}