//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#include "Truck.h"
#include <stdexcept>

Truck::Truck() : size(0) {
}

Truck::~Truck() {
}

int Truck::getCapacity() const {
    return TRUCK_CAPACITY;
}

int Truck::getSize() const {
    return size;
}

// Kontener na danej wysokości (0 = dół). Zła wysokość to błąd.
Container& Truck::at(int height) {
    if (height < 0 || height >= size) {
        throw std::out_of_range("No container at this height");
    }
    return containers[height];
}

// Kładzie kontener na wierzch. Pełna naczepa to błąd.
void Truck::take(Container container) {
    if (!canTake()) {
        throw std::out_of_range("Truck is full");
    }
    containers[size] = container;
    size++;
}

// Zdejmuje kontener z wierzchu. Pusta naczepa to błąd.
Container Truck::give() {
    if (!canGive()) {
        throw std::out_of_range("Truck is empty");
    }
    size--;
    Container top = containers[size];
    containers[size] = Container();   // opróżnij miejsce
    return top;
}