#ifndef INC_292756_SNAKEPLANSZA_H
#define INC_292756_SNAKEPLANSZA_H

enum TrybGry {MALO, SREDNIO, DUZO};

struct Field {
    bool hasFood;
    bool isDanger;
};


class SnakePlansza {
    Field board[20][20];
    int liczba_wierszy;
    int liczba_kolumn;

public:
    SnakePlansza() : SnakePlansza(20, 20, MALO) {}
    SnakePlansza(int szerokosc, int wysokosc, TrybGry tryb);
    int getBoardWidth() const;
    int getBoardHeight() const;
    bool czyFood(int wiersz, int kolumna) const;
    bool czyDanger(int wiersz, int kolumna) const;
    bool czyEmpty(int wiersz, int kolumna) const;
    void respawnFood(int wiersz, int kolumna);
    void debug_display() const;
};

#endif //INC_292756_SNAKEPLANSZA_H