#ifndef INC_292756_SNSFMLVIEW_H
#define INC_292756_SNSFMLVIEW_H
#include "wonsz.h"
#include "SnakePlansza.h"
#include <SFML/Graphics.hpp>

class SNSFMLView {
    SnakePlansza &plansza;
    wonsz &waz;
    sf::CircleShape jedzonko1;
    sf::RectangleShape pole;
    sf::RectangleShape danger;
    sf::RectangleShape glowa;
    sf::RectangleShape szyja;
    sf::RectangleShape cialoP;
    sf::RectangleShape cialoN;
    sf::RectangleShape ogon;

public:
    SNSFMLView(SnakePlansza &p, wonsz &w);
    void draw(sf::RenderWindow &window);
};

#endif //INC_292756_SNSFMLVIEW_H
