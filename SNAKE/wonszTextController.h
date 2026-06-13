#ifndef INC_292756_WONSZTEXTCONTROLLER_H
#define INC_292756_WONSZTEXTCONTROLLER_H

#include "wonsz.h"
#include "wonszTextView.h"

class wonszTextController {
    wonsz &waz;
    wonszTextView &view;
public:
    wonszTextController(wonsz &w, wonszTextView &v);
    void play();
};


#endif //INC_292756_WONSZTEXTCONTROLLER_H