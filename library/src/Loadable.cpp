//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#include "Loadable.h"

bool Loadable::canTake() const {
    return getSize() < getCapacity();
}

bool Loadable::canGive() const {
    return getSize() > 0;
}