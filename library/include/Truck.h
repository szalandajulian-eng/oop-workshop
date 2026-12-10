//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#ifndef OOPPROJECT_TRUCK_H
#define OOPPROJECT_TRUCK_H

#include "Container.h"
#include "Loadable.h"

const int TRUCK_CAPACITY = 2;   // ile kontenerów mieści naczepa

class Truck : public Loadable {
private:
    Container containers[TRUCK_CAPACITY];  // kontenery leżą jeden na drugim
    int size;                              // ile kontenerów jest na naczepie

public:
    Truck();
    ~Truck() override;

    int getCapacity() const override;
    int getSize() const override;
    Container& at(int height) override;
    void take(Container container) override;
    Container give() override;
};

#endif //OOPPROJECT_TRUCK_H