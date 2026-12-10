//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#ifndef OOPPROJECT_LOADABLE_H
#define OOPPROJECT_LOADABLE_H

#include "Container.h"

class Loadable {
public:
    virtual ~Loadable() = default;

    virtual int getCapacity() const = 0;   // ile kontenerów maksymalnie
    virtual int getSize() const = 0;       // ile kontenerów jest teraz
    virtual Container& at(int height) = 0; // kontener na danej pozycji
    virtual void take(Container container) = 0; // przyjmuje kontener
    virtual Container give() = 0;               // oddaje kontener

    bool canTake() const;   // jest wolne miejsce
    bool canGive() const;   // jest co oddać
};

#endif //OOPPROJECT_LOADABLE_H
