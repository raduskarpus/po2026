#include <SFML/Graphics.hpp>
#include "SnakePlansza.h"
#include "wonsz.h"
#include "SNSFMLView.h"
#include "SNSFMLController.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(1280, 920), "Snake SFML");

    SnakePlansza plansza(20, 20, SREDNIO);
    wonsz waz(plansza);
    SNSFMLView view(plansza, waz);
    SNSFMLController controller(waz);

    sf::Clock zegar;
    sf::Time czasKroku = sf::seconds(0.2f); // Szybkość węża

    // Przechowujemy kierunek, w którym aktualnie podąża wąż
    Kierunek aktualny_kierunek = GORA; // Początkowy kierunek startowy

    while (window.isOpen() && waz.getGameState() == TRWA) {
        sf::Event event;

        // 1. Obsługa klawiatury i AKTUALIZACJA kierunku
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Kontroler sprawdza klawisz i aktualizuje naszą zmienną w main
            aktualny_kierunek = controller.Event(event, aktualny_kierunek);
        }

        // 2. Automatyczny krok co 0.2 sekundy w aktualnym kierunku
        if (zegar.getElapsedTime() >= czasKroku) {

            // Wywołujemy turn z kierunkiem, który pamięta pamięć programu
            waz.turn(aktualny_kierunek);

            zegar.restart();
        }

        // 3. Rysowanie
        window.clear();
        view.draw(window);
        window.display();
    }

    // Ekran końca gry (opcjonalnie)
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }
        window.clear(sf::Color::Black);
        // Tutaj można dodać komunikat o wygranej/przegranej
        window.display();
    }

    return 0;
}