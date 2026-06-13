#include "SNSFMLView.h"
#include <iostream>

SNSFMLView::SNSFMLView(SnakePlansza &p, wonsz &w) : plansza(p), waz(w) {

    pole.setSize({36.f, 36.f});
    pole.setOutlineThickness(2.f);
    pole.setOutlineColor(sf::Color::Black);
    jedzonko1.setRadius(16.f);
    jedzonko1.setFillColor(sf::Color(0, 128, 0));
    jedzonko1.setOutlineThickness(1.f);
    jedzonko1.setOutlineColor(sf::Color::Black);
    glowa.setSize({36.f, 36.f});
    glowa.setFillColor(sf::Color(100, 0, 0));
    szyja.setSize({36.f, 36.f});
    szyja.setFillColor(sf::Color(0, 0, 0));
    cialoP.setSize({36.f, 36.f});
    cialoP.setFillColor(sf::Color(255, 255, 0));
    cialoN.setSize({36.f, 36.f});
    cialoN.setFillColor(sf::Color(0, 0, 0));
    ogon.setSize({36.f, 36.f});
    ogon.setFillColor(sf::Color(0, 0, 0));
}

void SNSFMLView::draw(sf::RenderWindow &window) {
    int liczba_wierszy = plansza.getBoardHeight();
    int liczba_kolumn = plansza.getBoardWidth();

    for (int wiersz = 0; wiersz < liczba_wierszy; wiersz++) {
        for (int kolumna = 0; kolumna < liczba_kolumn; kolumna++) {

            float p_X = 18.f + kolumna * 36.f;
            float p_Y = 18.f + wiersz * 36.f;

            char info = waz.getFieldInfo(wiersz, kolumna);
            pole.setPosition(p_X, p_Y);

            if (info == '.') {
                pole.setFillColor(sf::Color(100, 100, 100));
                window.draw(pole);
            } else if (info == '-') {
                pole.setFillColor(sf::Color(250, 75, 0));
                window.draw(pole);
            } else if (info == 'G') {
                pole.setFillColor(sf::Color(100, 0, 0));
                window.draw(pole);
            } else if (info == 'N') {
                pole.setFillColor(sf::Color(0, 0, 0));
                window.draw(pole);
            } else if (info == 'B') {
                pole.setFillColor(sf::Color(255, 255, 0));
                window.draw(pole);
            } else if (info == 'E') {
                ogon.setFillColor(sf::Color(0, 0, 0));
                window.draw(pole);
            } else if (info == 'F') {
                jedzonko1.setPosition(p_X + 1.f, p_Y + 1.f);
                pole.setFillColor(sf::Color(100, 100, 100));
                window.draw(pole);
                window.draw(jedzonko1);
            }
        }
    }
}