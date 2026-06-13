#ifndef INC_292756_SNSFMLCONTROLLER_H
#define INC_292756_SNSFMLCONTROLLER_H

#include <SFML/Graphics.hpp>
#include "wonsz.h"

class SNSFMLController {
    wonsz &waz;
public:
    SNSFMLController(wonsz &w);
    //void Event(sf::Event &event);
    Kierunek Event(sf::Event &event, Kierunek aktualny);
};


#endif //INC_292756_SNSFMLCONTROLLER_H
