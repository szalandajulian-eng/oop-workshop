//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#include <boost/test/unit_test.hpp>
#include "LoadStrategyTest.h"

// Pomocnik: kontener o danym numerze, tarze i wytrzymałości.
static Container makeContainer(int number, double tare, double strength) {
    Container c(number);
    c.setTare(tare);
    c.setStrength(strength);
    return c;
}

BOOST_AUTO_TEST_SUITE(LoadStrategyTestSuite)

// Test 1: FreePlace - pusty stos przyjmie kontener
BOOST_AUTO_TEST_CASE(testFreePlace_emptyStack_canPutDown) {
    CheckFreePlaceStrategy strategy;
    ContainerStack stack;
    BOOST_CHECK(strategy.canPutDown(Container(1), stack));
}

// Test 2: FreePlace - pełny stos nie przyjmie kontenera
BOOST_AUTO_TEST_CASE(testFreePlace_fullStack_cannotPutDown) {
    CheckFreePlaceStrategy strategy;
    ContainerStack stack;
    for (int i = 1; i <= stack.getCapacity(); i++) {
        stack.take(Container(i));
    }
    BOOST_CHECK(!strategy.canPutDown(Container(99), stack));
}

// Test 3: FreePlace - waga nie ma znaczenia
BOOST_AUTO_TEST_CASE(testFreePlace_ignoresWeight_canPutDown) {
    CheckFreePlaceStrategy strategy;
    ContainerStack stack;
    stack.take(makeContainer(1, 10, 0));            // wytrzymałość 0
    BOOST_CHECK(strategy.canPutDown(makeContainer(2, 500, 0), stack));
}

// Test 4: PlaceAndWeight - pusty stos przyjmie kontener
BOOST_AUTO_TEST_CASE(testPlaceAndWeight_emptyStack_canPutDown) {
    CheckPlaceAndWeightStrategy strategy;
    ContainerStack stack;
    BOOST_CHECK(strategy.canPutDown(makeContainer(1, 50, 0), stack));
}

// Test 5: PlaceAndWeight - pełny stos nie przyjmie kontenera
BOOST_AUTO_TEST_CASE(testPlaceAndWeight_fullStack_cannotPutDown) {
    CheckPlaceAndWeightStrategy strategy;
    ContainerStack stack;
    for (int i = 1; i <= stack.getCapacity(); i++) {
        stack.take(makeContainer(i, 1, 1000));
    }
    BOOST_CHECK(!strategy.canPutDown(makeContainer(99, 1, 0), stack));
}

// Test 6: PlaceAndWeight - kontener pod spodem wytrzyma nowy
BOOST_AUTO_TEST_CASE(testPlaceAndWeight_strongEnough_canPutDown) {
    CheckPlaceAndWeightStrategy strategy;
    ContainerStack stack;
    stack.take(makeContainer(1, 100, 100));         // wytrzymuje 100
    BOOST_CHECK(strategy.canPutDown(makeContainer(2, 50, 0), stack));   // naciska 50
}

// Test 7: PlaceAndWeight - kontener pod spodem jest za słaby
BOOST_AUTO_TEST_CASE(testPlaceAndWeight_tooWeak_cannotPutDown) {
    CheckPlaceAndWeightStrategy strategy;
    ContainerStack stack;
    stack.take(makeContainer(1, 100, 30));          // wytrzymuje tylko 30
    BOOST_CHECK(!strategy.canPutDown(makeContainer(2, 50, 0), stack));  // naciska 50
}

// Test 8: PlaceAndWeight - dolny kontener musi unieść też wszystko nad sobą
BOOST_AUTO_TEST_CASE(testPlaceAndWeight_bottomOverloaded_cannotPutDown) {
    CheckPlaceAndWeightStrategy strategy;
    ContainerStack stack;
    stack.take(makeContainer(1, 100, 100));         // dół: wytrzymuje 100
    stack.take(makeContainer(2, 60, 100));          // środek: waży 60
    // nowy waży 50: środek dźwiga 50 (ok), dół dźwiga 60 + 50 = 110 (za dużo)
    BOOST_CHECK(!strategy.canPutDown(makeContainer(3, 50, 0), stack));
}

// Test 9: PlaceAndWeight - ten sam stos, lżejszy kontener mieści się w limitach
BOOST_AUTO_TEST_CASE(testPlaceAndWeight_lighterContainer_canPutDown) {
    CheckPlaceAndWeightStrategy strategy;
    ContainerStack stack;
    stack.take(makeContainer(1, 100, 100));
    stack.take(makeContainer(2, 60, 100));
    // nowy waży 30: środek dźwiga 30, dół dźwiga 60 + 30 = 90 (ok)
    BOOST_CHECK(strategy.canPutDown(makeContainer(3, 30, 0), stack));
}

// Test 10: strategie działają przez referencję do interfejsu (polimorfizm)
BOOST_AUTO_TEST_CASE(testStrategy_usedAsInterface_behavesDifferently) {
    CheckFreePlaceStrategy free;
    CheckPlaceAndWeightStrategy weight;
    ContainerStack stack;
    stack.take(makeContainer(1, 100, 30));
    Container heavy = makeContainer(2, 50, 0);

    LoadStrategyTest& a = free;
    LoadStrategyTest& b = weight;
    BOOST_CHECK(a.canPutDown(heavy, stack));    // jest miejsce
    BOOST_CHECK(!b.canPutDown(heavy, stack));   // ale dół za słaby
}

BOOST_AUTO_TEST_SUITE_END()