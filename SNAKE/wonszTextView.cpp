#include <iostream>
#include "wonszTextView.h"

wonszTextView::wonszTextView(SnakePlansza &p, wonsz &w) : plansza(p), waz(w) {}

void wonszTextView::display() {
    int liczba_wierszy = plansza.getBoardHeight();
    int liczba_kolumn = plansza.getBoardWidth();

    for (int wiersz = 0; wiersz<liczba_wierszy; wiersz++) {
        for (int kolumna = 0; kolumna<liczba_kolumn; kolumna++) {
            std::cout << "[" << waz.getFieldInfo(wiersz, kolumna) << "]";

        }
        std::cout<<std::endl;
    }
}