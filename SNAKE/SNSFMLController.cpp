#include "SNSFMLController.h"

SNSFMLController::SNSFMLController(wonsz &w) : waz(w) {}

Kierunek SNSFMLController::Event(sf::Event &event, Kierunek aktualny) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
            return GORA;
        }
        else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
            return DOL;
        }
        else if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A) {
            return LEWO;
        }
        else if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D) {
            return PRAWO;
        }
    }
    return aktualny; // Jeśli nic nie wciśnięto, zwraca stary kierunek
}