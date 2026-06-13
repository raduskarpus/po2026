#include "wonsz.h"
#include <iostream>
#include <vector>
#include <utility>
#include <cmath>

wonsz::wonsz(SnakePlansza &p) : plansza(p) {
    dlugosc = 3;
    int szerokosc = plansza.getBoardWidth();
    int wysokosc = plansza.getBoardHeight();

    int sWiersz = wysokosc/2 - 1;
    int sKolumna = szerokosc/2 - 1;

    cialo.push_back({sWiersz, sKolumna});
    cialo.push_back({sWiersz+1, sKolumna});
    cialo.push_back({sWiersz+2, sKolumna});
}

void wonsz::turn(Kierunek kier) {

    int gWiersz = cialo[0].first;
    int gKolumna = cialo[0].second;
    int sWiersz = cialo[1].first;
    int sKolumna = cialo[1].second;

    int nWiersz = gWiersz;
    int nKolumna = gKolumna;

    if (kier == GORA) {
        if (gWiersz - 1 == sWiersz && gKolumna == sKolumna) {
            nWiersz += 1; // Jeśli u góry jest szyja, idź w dół (ignoruj błędny ruch)
        } else {
            nWiersz -= 1; // Wiersze maleją w górę ekranu
        }
    }
    else if (kier == DOL) {
        if (gWiersz + 1 == sWiersz && gKolumna == sKolumna) {
            nWiersz -= 1; // Jeśli pod spodem jest szyja, idź w górę
        } else {
            nWiersz += 1; // Wiersze rosną w dół ekranu
        }
    }
    else if (kier == LEWO) {
        if (gWiersz == sWiersz && gKolumna - 1 == sKolumna) {
            nKolumna += 1;
        } else {
            nKolumna -= 1;
        }
    }
    else if (kier == PRAWO) {
        if (gWiersz == sWiersz && gKolumna + 1 == sKolumna) {
            nKolumna -= 1;
        } else {
            nKolumna += 1;
        }
    }
    cialo.insert(cialo.begin(), {nWiersz, nKolumna});

    if (powiekszenie() == true) {
        changeFood();
    } else {
        cialo.pop_back();
    }
}

bool wonsz::powiekszenie() {
    int gWiersz = cialo[0].first;
    int gKolumna = cialo[0].second;

    if (plansza.czyFood(gWiersz, gKolumna) == true) {
        dlugosc += 1;
        plansza.respawnFood(gWiersz, gKolumna);
        return true;
    }
    return false;
}

StanGry wonsz::getGameState() const {

    int liczba_kolumn = plansza.getBoardWidth();
    int liczba_wierszy = plansza.getBoardHeight();

    int gWiersz = cialo[0].first;
    int gKolumna = cialo[0].second;

    if (plansza.czyDanger(gWiersz, gKolumna) == true) {
        return PRZEGRANA;
    }

    for (int dl = 1
        ; dl<dlugosc; dl++) {
        if (gWiersz == cialo[dl].first && gKolumna == cialo[dl].second){
                return PRZEGRANA;
        }
    }
    if (dlugosc == (liczba_wierszy-2)*(liczba_kolumn-2)) {
        return WYGRANA;
    }

    return TRWA;
}

void wonsz::changeFood() {

    int liczba_kolumn = plansza.getBoardWidth();
    int liczba_wierszy = plansza.getBoardHeight();

    int wiersz = rand() % (liczba_wierszy-1);
    int kolumna = rand() % (liczba_kolumn -1);

    bool czy_uderza = false;

    for (int dl = 0; dl<dlugosc; dl++) {
        if (cialo[dl].first == wiersz && cialo[dl].second == kolumna) {
            czy_uderza = true;
            break;
        }
    }

    while (plansza.czyDanger(wiersz, kolumna) == true || czy_uderza == true) {
        for (int dl = 0; dl<dlugosc; dl++) {
            if (cialo[dl].first == wiersz || cialo[dl].second == kolumna) {
                czy_uderza = true;
                break;
            }
        }
        wiersz = rand() % (liczba_wierszy-1);
        kolumna = rand() % (liczba_kolumn-1);
    }
    plansza.respawnFood(wiersz,kolumna);
}

char wonsz::getFieldInfo(int wiersz, int kolumna) const {
    for (int dl = 0; dl < dlugosc; dl++) {
        if (wiersz == cialo[dl].first && kolumna == cialo[dl].second) {
            if (dl == 0) {
                return 'G';
            } else if (dl == 1) {
                return 'N';
            } else if (dl == dlugosc-1) {
                return 'E';
            } else {
                return 'B';
            }
        }
    }

    if (plansza.czyDanger(wiersz, kolumna) == true) {
        return '-';
    } else if (plansza.czyFood(wiersz, kolumna) == true) {
        return 'F';
    } else if (plansza.czyEmpty(wiersz,kolumna) == true) {
        return '.';
    }
    return 0;
}
