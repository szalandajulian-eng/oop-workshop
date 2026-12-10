//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#include "LoadStrategyTest.h"

bool CheckFreePlaceStrategy::canPutDown(const Container&, ContainerStack& stack) const {
    return stack.canTake();
}

bool CheckPlaceAndWeightStrategy::canPutDown(const Container& container, ContainerStack& stack) const {
    if (!stack.canTake()) {
        return false;
    }
    // Idziemy od wierzchu w dół. "above" to ciężar, który naciska
    // na kontener o danej wysokości.
    double above = container.getGrossWeight();
    for (int i = stack.getSize() - 1; i >= 0; i--) {
        if (stack.at(i).getStrength() < above) {
            return false;
        }
        above += stack.at(i).getGrossWeight();
    }
    return true;
}