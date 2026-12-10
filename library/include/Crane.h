//
// Created by Julian Szałanda-Ośniecki on 20/11/2026.
//

#ifndef OOPPROJECT_CRANE_H
#define OOPPROJECT_CRANE_H

#include <memory>
#include "Container.h"
#include "ContainerStack.h"
#include "Loadable.h"
#include "LoadStrategyTest.h"

const unsigned MAX_STACKS = 5;   // ile stosów jest na placu

const int PARKED = -1;
const int OVER_TRAILER = -2;

class Crane {
private:
    int position;                       // gdzie jest dźwig
    ContainerStack storage[MAX_STACKS]; // plac składowy
    Container container;                // to, co dźwig trzyma
    std::shared_ptr<LoadStrategyTest> strategy;  // zasady kładzenia kontenerów na stosie

public:
    explicit Crane(std::shared_ptr<LoadStrategyTest> strategy);

    // pytania o stan
    bool isParked() const;
    bool isLoaded() const;
    bool isUnloaded() const;
    bool isWaitingEmpty() const;
    bool isWaitingFull() const;

    // operacje
    void park();
    void loadFrom(Loadable& source);     // bierze kontener z naczepy/stosu
    void unloadOnto(Loadable& target);   // odkłada kontener na naczepę/stos
    void forward(int steps);
    void backward(int steps);
    void pickUp();
    void putDown();

    // strategia
    void changeStrategy(std::shared_ptr<LoadStrategyTest> newStrategy);

    // odczyt
    int getPosition() const;
    Container& getContainer();
    ContainerStack& stackAt(int index);

    bool canPickUp();
    bool canPutDown();
};

#endif //OOPPROJECT_CRANE_H