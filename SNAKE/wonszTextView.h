//
// Created by Radosław Pękała on 22/05/2026.
//

#ifndef INC_292756_WONSZTEXTVIEW_H
#define INC_292756_WONSZTEXTVIEW_H

#include "SnakePlansza.h"
#include "wonsz.h"

class wonszTextView {
    SnakePlansza &plansza;
    wonsz &waz;
public:
    wonszTextView(SnakePlansza &p, wonsz &w);
    void display();
};


#endif //INC_292756_WONSZTEXTVIEW_H