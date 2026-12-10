//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#ifndef OOPPROJECT_LOADSTRATEGY_H
#define OOPPROJECT_LOADSTRATEGY_H

#include "Container.h"
#include "ContainerStack.h"

// Interfejs: czy dany kontener wolno położyć na danym stosie?
class LoadStrategy {
public:
    virtual ~LoadStrategy() = default;
    virtual bool canPutDown(const Container& container, ContainerStack& stack) const = 0;
};

// Sprawdza tylko, czy na stosie jest wolne miejsce.
class CheckFreePlaceStrategy : public LoadStrategy {
public:
    bool canPutDown(const Container& container, ContainerStack& stack) const override;
};

// Sprawdza wolne miejsce oraz to, czy kontenery pod spodem
// wytrzymają ciężar nowego kontenera i wszystkiego nad nimi.
class CheckPlaceAndWeightStrategy : public LoadStrategy {
public:
    bool canPutDown(const Container& container, ContainerStack& stack) const override;
};

#endif //OOPPROJECT_LOADSTRATEGY_H