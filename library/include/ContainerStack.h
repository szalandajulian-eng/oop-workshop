//
// Created by Julian Szałanda-Ośniecki on 12/11/2026.
//

#ifndef OOPPROJECT_CONTAINERSTACK_H
#define OOPPROJECT_CONTAINERSTACK_H

#include <vector>
#include "Container.h"
#include "Loadable.h"

const unsigned MAX_HEIGHT = 10;

class ContainerStack : public Loadable {
private:
    std::vector<Container> containers;

public:
    ContainerStack();
    ~ContainerStack() override;

    int getCapacity() const override;
    int getSize() const override;
    Container& at(int height) override;
    void take(Container container) override;
    Container give() override;
};

#endif //OOPPROJECT_CONTAINERSTACK_H
