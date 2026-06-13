#ifndef INC_292756_WONSZ_H
#define INC_292756_WONSZ_H
#include "SnakePlansza.h"
#include <iostream>
#include <vector>
#include <utility>
#include <cmath>

enum StanGry {PRZEGRANA, WYGRANA, TRWA};
enum Kierunek {LEWO, PRAWO, GORA, DOL};

class wonsz {
    SnakePlansza &plansza;
    std::vector<std::pair<int,int>> cialo;
    int dlugosc;
public:
    wonsz(SnakePlansza &p);
    bool powiekszenie();
    void changeFood();
    void turn(Kierunek kier);
    StanGry getGameState() const;
    char getFieldInfo(int wiersz, int kolumna) const;
};


#endif //INC_292756_WONSZ_H