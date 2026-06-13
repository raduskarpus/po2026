#include "wonszTextController.h"
#include <iostream>
#include <chrono>
#include <thread>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <unistd.h>
    #include <sys/select.h>
    #include <termios.h>

    void setTerminalMode(bool enableRaw) {
        static struct termios oldt, newt;
        if (enableRaw) {
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        } else {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        }
    }

    int _kbhit() {
        struct timeval tv = { 0L, 0L };
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(0, &fds);
        return select(1, &fds, NULL, NULL, &tv) > 0;
    }

    char _getch() {
        char buf = 0;
        if (read(0, &buf, 1) < 0) perror("read()");
        return (buf);
    }
#endif

wonszTextController::wonszTextController(wonsz &w, wonszTextView &v) : waz(w), view(v) {}

void wonszTextController::play() {
    char wybor = ' ';

    Kierunek aktualny_kierunek = GORA;

    #ifndef _WIN32
        setTerminalMode(true);
    #endif

    while (waz.getGameState() == TRWA) {
        view.display();
        std::cout << "Sterowanie WASD: W-gora, S-dol, A-lewo, D-prawo" << std::endl;

        bool gracz_skrecil = false;

        for (int i = 0; i < 10; i++) {
            if (_kbhit()) {
                wybor = _getch();

                Kierunek nowy_kierunek = aktualny_kierunek;

                if (wybor == 'W' || wybor == 'w') nowy_kierunek = GORA;
                else if (wybor == 'S' || wybor == 's') nowy_kierunek = DOL;
                else if (wybor == 'A' || wybor == 'a') nowy_kierunek = LEWO;
                else if (wybor == 'D' || wybor == 'd') nowy_kierunek = PRAWO;

                if (nowy_kierunek != aktualny_kierunek) {
                    aktualny_kierunek = nowy_kierunek;

                    waz.turn(aktualny_kierunek);
                    gracz_skrecil = true;

                    break;
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        if (!gracz_skrecil) {
            waz.turn(aktualny_kierunek);
        }

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    #ifndef _WIN32
        setTerminalMode(false);
    #endif

    view.display();

    if (waz.getGameState() == WYGRANA) {
        std::cout << "WYGRANA!" << std::endl;
    } else {
        std::cout << "KONIEC GRY - Wonsz zginal!" << std::endl;
    }
}