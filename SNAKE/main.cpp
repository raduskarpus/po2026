#include "SnakePlansza.h"
#include "wonsz.h"
#include "wonszTextView.h"
#include "wonszTextController.h"
#include <cstdlib>
#include <ctime>

int main() {
    srand(static_cast<unsigned int>(time(NULL)));
    SnakePlansza plansza(19,17,MALO);
    wonsz waz(plansza);
    wonszTextView view (plansza, waz);
    wonszTextController ctrl (waz, view);
    ctrl.play();
    return 0;
}