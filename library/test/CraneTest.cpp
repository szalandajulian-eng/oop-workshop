//
// Created by Julian Szałanda-Ośniecki on 20/11/2026.
//

#include <boost/test/unit_test.hpp>
#include <memory>
#include "Crane.h"
#include "Truck.h"
#include "LoadStrategyTest.h"
#include <stdexcept>

// Pomocnik: domyślna strategia używana w większości testów.
static std::shared_ptr<LoadStrategyTest> freePlace() {
    return std::make_shared<CheckFreePlaceStrategy>();
}

// Mock: strategia o z góry ustalonej odpowiedzi (test dźwigu w izolacji).
class FixedAnswerStrategy : public LoadStrategyTest {
private:
    bool answer;
public:
    explicit FixedAnswerStrategy(bool answer) : answer(answer) {}
    bool canPutDown(const Container&, ContainerStack&) const override {
        return answer;
    }
};

// Pomocnik: kontener o danej tarze i wytrzymałości.
static Container makeContainer(int number, double tare, double strength) {
    Container c(number);
    c.setTare(tare);
    c.setStrength(strength);
    return c;
}

// Pomocnik: ładuje na dźwig kontener o danym numerze (przez naczepę).
static void loadOnCrane(Crane& crane, int number) {
    Truck truck;
    truck.take(Container(number));
    crane.loadFrom(truck);
}

// Pomocnik: ładuje na dźwig gotowy kontener (przez naczepę).
static void loadContainerOnCrane(Crane& crane, const Container& c) {
    Truck truck;
    truck.take(c);
    crane.loadFrom(truck);
}

// Pomocnik: rozładowuje dźwig i zwraca kontener (przez naczepę).
static Container unloadFromCrane(Crane& crane) {
    Truck truck;
    crane.unloadOnto(truck);
    return truck.give();
}

BOOST_AUTO_TEST_SUITE(CraneTestSuite)

// Test 1: nowy dźwig jest zaparkowany i pusty
BOOST_AUTO_TEST_CASE(Crane_NewCrane_IsParkedAndEmpty) {
    Crane crane(freePlace());
    BOOST_CHECK(crane.isParked());
    BOOST_CHECK(!crane.isLoaded());
    BOOST_CHECK(!crane.isUnloaded());
    BOOST_CHECK(!crane.isWaitingEmpty());
    BOOST_CHECK(!crane.isWaitingFull());
    BOOST_CHECK_EQUAL(crane.getPosition(), PARKED);
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 0);
}

// Test 2: backward z parkingu ustawia dźwig nad naczepą (pusty)
BOOST_AUTO_TEST_CASE(Crane_BackwardFromParked_IsOverTrailerAndUnloaded) {
    Crane crane(freePlace());
    crane.backward(1);
    BOOST_CHECK_EQUAL(crane.getPosition(), OVER_TRAILER);
    BOOST_CHECK(crane.isUnloaded());
    BOOST_CHECK(!crane.isParked());
}

// Test 3: forward z parkingu ustawia dźwig nad stosem 0 (czeka pusty)
BOOST_AUTO_TEST_CASE(Crane_ForwardFromParked_IsWaitingEmptyOverFirstStack) {
    Crane crane(freePlace());
    crane.forward(1);
    BOOST_CHECK_EQUAL(crane.getPosition(), 0);
    BOOST_CHECK(crane.isWaitingEmpty());
}

// Test 4: dźwig dojeżdża do ostatniego stosu
BOOST_AUTO_TEST_CASE(Crane_ForwardToLastStack_PositionIsLastStack) {
    Crane crane(freePlace());
    crane.forward(static_cast<int>(MAX_STACKS));   // -1 + 5 = 4
    BOOST_CHECK_EQUAL(crane.getPosition(), static_cast<int>(MAX_STACKS) - 1);
}

// Test 5: ruch za ostatni stos rzuca wyjątek, pozycja bez zmian
BOOST_AUTO_TEST_CASE(Crane_ForwardBeyondLastStack_ExceptionThrown) {
    Crane crane(freePlace());
    BOOST_CHECK_THROW(crane.forward(static_cast<int>(MAX_STACKS) + 1), std::out_of_range);
    BOOST_CHECK_EQUAL(crane.getPosition(), PARKED);   // pozycja bez zmian
}

// Test 6: ruch za naczepę rzuca wyjątek, pozycja bez zmian
BOOST_AUTO_TEST_CASE(Crane_BackwardBeyondTrailer_ExceptionThrown) {
    Crane crane(freePlace());
    BOOST_CHECK_THROW(crane.backward(2), std::out_of_range);   // -1 - 2 = -3
    BOOST_CHECK_EQUAL(crane.getPosition(), PARKED);
}

// Test 7: pusty dźwig można zaparkować
BOOST_AUTO_TEST_CASE(Crane_ForwardThenPark_IsParked) {
    Crane crane(freePlace());
    crane.forward(2);
    crane.park();
    BOOST_CHECK(crane.isParked());
}

// Test 8: załadunek nad naczepą, dźwig trzyma kontener
BOOST_AUTO_TEST_CASE(Crane_LoadOverTrailer_IsLoadedAndHoldsContainer) {
    Crane crane(freePlace());
    crane.backward(1);
    loadOnCrane(crane, 7);
    BOOST_CHECK(crane.isLoaded());
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 7);
}

// Test 9: załadunek przy zaparkowanym dźwigu rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_LoadWhileParked_ExceptionThrown) {
    Crane crane(freePlace());
    BOOST_CHECK_THROW(loadOnCrane(crane, 7), std::logic_error);
}

// Test 10: załadunek pełnego dźwigu rzuca wyjątek, stary kontener zostaje
BOOST_AUTO_TEST_CASE(Crane_LoadWhenAlreadyLoaded_ExceptionThrown) {
    Crane crane(freePlace());
    crane.backward(1);
    loadOnCrane(crane, 7);
    BOOST_CHECK_THROW(loadOnCrane(crane, 8), std::logic_error);
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 7);   // stary kontener został
}

// Test 11: parkowanie z kontenerem rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_ParkWhileLoaded_ExceptionThrown) {
    Crane crane(freePlace());
    crane.backward(1);
    loadOnCrane(crane, 7);
    BOOST_CHECK_THROW(crane.park(), std::logic_error);
    BOOST_CHECK(crane.isLoaded());                            // nadal nad naczepą
}

// Test 12: rozładunek oddaje kontener, dźwig jest pusty
BOOST_AUTO_TEST_CASE(Crane_Unload_ReturnsContainerAndCraneIsEmpty) {
    Crane crane(freePlace());
    crane.backward(1);
    loadOnCrane(crane, 7);
    Container c = unloadFromCrane(crane);
    BOOST_CHECK_EQUAL(c.getNumber(), 7);
    BOOST_CHECK(crane.isUnloaded());
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 0);
}

// Test 13: rozładunek pustego dźwigu rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_UnloadWhenEmpty_ExceptionThrown) {
    Crane crane(freePlace());
    crane.backward(1);
    BOOST_CHECK_THROW(unloadFromCrane(crane), std::logic_error);
}

// Test 14: ujemna liczba kroków wyprowadzająca poza zakres rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_NegativeSteps_ExceptionThrown) {
    Crane crane(freePlace());
    BOOST_CHECK_THROW(crane.forward(-5), std::out_of_range);
    BOOST_CHECK_THROW(crane.backward(-10), std::out_of_range);
    BOOST_CHECK_EQUAL(crane.getPosition(), PARKED);
}

// Test 15: stackAt() ze złym indeksem rzuca wyjątek, z dobrym nie
BOOST_AUTO_TEST_CASE(Crane_StackAtInvalidIndex_ExceptionThrown) {
    Crane crane(freePlace());
    BOOST_CHECK_THROW(crane.stackAt(-1), std::out_of_range);
    BOOST_CHECK_THROW(
        crane.stackAt(static_cast<int>(MAX_STACKS)),
        std::out_of_range);
    BOOST_CHECK_NO_THROW(crane.stackAt(0));
}

// Test 16: pickUp zdejmuje kontener ze stosu pod dźwigiem
BOOST_AUTO_TEST_CASE(Crane_PickUp_TakesContainerFromStack) {
    Crane crane(freePlace());
    crane.stackAt(0).take(Container(5));
    crane.forward(1);                  // nad stosem 0
    BOOST_CHECK(crane.canPickUp());
    crane.pickUp();
    BOOST_CHECK(crane.isWaitingFull());
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 5);
    BOOST_CHECK_EQUAL(crane.stackAt(0).getSize(), 0);
}

// Test 17: canPickUp jest false, gdy dźwig zaparkowany lub stos pusty
BOOST_AUTO_TEST_CASE(Crane_CanPickUp_FalseWhenParkedOrStackEmpty) {
    Crane crane(freePlace());
    BOOST_CHECK(!crane.canPickUp());   // zaparkowany
    crane.forward(1);
    BOOST_CHECK(!crane.canPickUp());   // pusty stos
}

// Test 18: pickUp z pustego stosu rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_PickUpFromEmptyStack_ExceptionThrown) {
    Crane crane(freePlace());
    crane.forward(1);
    BOOST_CHECK_THROW(crane.pickUp(), std::logic_error);
}

// Test 19: putDown kładzie kontener na stos, dźwig jest pusty
BOOST_AUTO_TEST_CASE(Crane_PutDown_PutsContainerOnStack) {
    Crane crane(freePlace());
    crane.backward(1);                 // nad naczepą
    loadOnCrane(crane, 7);
    crane.forward(2);                  // nad stosem 0
    BOOST_CHECK(crane.canPutDown());
    crane.putDown();
    BOOST_CHECK(crane.isWaitingEmpty());
    BOOST_CHECK_EQUAL(crane.stackAt(0).getSize(), 1);
    BOOST_CHECK_EQUAL(crane.stackAt(0).at(0).getNumber(), 7);
}

// Test 20: putDown pustym dźwigiem rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_PutDownWhenEmpty_ExceptionThrown) {
    Crane crane(freePlace());
    crane.forward(1);
    BOOST_CHECK(!crane.canPutDown());
    BOOST_CHECK_THROW(crane.putDown(), std::logic_error);
}

// Test 21: putDown na pełny stos rzuca wyjątek, dźwig dalej trzyma kontener
BOOST_AUTO_TEST_CASE(Crane_PutDownOnFullStack_ExceptionThrown) {
    Crane crane(freePlace());
    for (int i = 1; i <= static_cast<int>(MAX_HEIGHT); ++i) {
        crane.stackAt(0).take(Container(i));
    }
    crane.backward(1);
    loadOnCrane(crane, 99);
    crane.forward(2);
    BOOST_CHECK(!crane.canPutDown());
    BOOST_CHECK_THROW(crane.putDown(), std::logic_error);
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 99);
}

// ----- loadFrom / unloadOnto -----

// Test 22: loadFrom zabiera kontener z wierzchu naczepy
BOOST_AUTO_TEST_CASE(Crane_LoadFromTruck_CraneLoadedTruckLosesTopContainer) {
    Crane crane(freePlace());
    crane.backward(1);
    Truck truck;
    truck.take(Container(1));
    truck.take(Container(2));
    crane.loadFrom(truck);
    BOOST_CHECK(crane.isLoaded());
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 2);
    BOOST_CHECK_EQUAL(truck.getSize(), 1);
}

// Test 23: loadFrom z pustej naczepy rzuca wyjątek, dźwig zostaje pusty
BOOST_AUTO_TEST_CASE(Crane_LoadFromEmptyTruck_ExceptionThrown) {
    Crane crane(freePlace());
    crane.backward(1);
    Truck truck;
    BOOST_CHECK_THROW(crane.loadFrom(truck), std::logic_error);
    BOOST_CHECK(crane.isUnloaded());
}

// Test 24: loadFrom przy zaparkowanym dźwigu rzuca wyjątek, naczepa bez zmian
BOOST_AUTO_TEST_CASE(Crane_LoadFromWhenParked_ExceptionThrown) {
    Crane crane(freePlace());
    Truck truck;
    truck.take(Container(1));
    BOOST_CHECK_THROW(crane.loadFrom(truck), std::logic_error);
    BOOST_CHECK_EQUAL(truck.getSize(), 1);
}

// Test 25: unloadOnto odkłada kontener na naczepę, dźwig jest pusty
BOOST_AUTO_TEST_CASE(Crane_UnloadOntoTruck_TruckGetsContainer) {
    Crane crane(freePlace());
    crane.backward(1);
    loadOnCrane(crane, 7);
    Truck target;
    crane.unloadOnto(target);
    BOOST_CHECK(crane.isUnloaded());
    BOOST_CHECK_EQUAL(target.getSize(), 1);
    BOOST_CHECK_EQUAL(target.at(0).getNumber(), 7);
}

// Test 26: unloadOnto na pełną naczepę rzuca wyjątek, dźwig dalej trzyma kontener
BOOST_AUTO_TEST_CASE(Crane_UnloadOntoFullTruck_ExceptionThrown) {
    Crane crane(freePlace());
    crane.backward(1);
    loadOnCrane(crane, 7);
    Truck full;
    full.take(Container(1));
    full.take(Container(2));
    BOOST_CHECK_THROW(crane.unloadOnto(full), std::logic_error);
    BOOST_CHECK(crane.isLoaded());
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 7);
}

// ----- Strategie -----

// Test 27: dźwig bez strategii (nullptr) nie może powstać
BOOST_AUTO_TEST_CASE(Crane_NullStrategy_ExceptionThrown) {
    BOOST_CHECK_THROW(Crane crane(nullptr), std::invalid_argument);
}

// Test 28: changeStrategy(nullptr) rzuca wyjątek
BOOST_AUTO_TEST_CASE(Crane_ChangeToNullStrategy_ExceptionThrown) {
    Crane crane(freePlace());
    BOOST_CHECK_THROW(crane.changeStrategy(nullptr), std::invalid_argument);
}

// Test 29: mock "zawsze nie" blokuje putDown mimo wolnego miejsca
BOOST_AUTO_TEST_CASE(Crane_MockStrategyAlwaysNo_CannotPutDown) {
    Crane crane(std::make_shared<FixedAnswerStrategy>(false));
    crane.backward(1);
    loadOnCrane(crane, 7);
    crane.forward(2);
    BOOST_CHECK(!crane.canPutDown());
    BOOST_CHECK_THROW(crane.putDown(), std::logic_error);
    BOOST_CHECK_EQUAL(crane.getContainer().getNumber(), 7);
}

// Test 30: mock "zawsze tak" pozwala położyć kontener
BOOST_AUTO_TEST_CASE(Crane_MockStrategyAlwaysYes_CanPutDown) {
    Crane crane(std::make_shared<FixedAnswerStrategy>(true));
    crane.backward(1);
    loadOnCrane(crane, 7);
    crane.forward(2);
    BOOST_CHECK(crane.canPutDown());
    crane.putDown();
    BOOST_CHECK_EQUAL(crane.stackAt(0).getSize(), 1);
}

// Test 31: zaparkowany dźwig nie może odłożyć kontenera, nawet gdy strategia mówi "tak"
BOOST_AUTO_TEST_CASE(Crane_MockStrategyYesButNotWaitingFull_CannotPutDown) {
    Crane crane(std::make_shared<FixedAnswerStrategy>(true));
    BOOST_CHECK(!crane.canPutDown());
}

// Test 32: changeStrategy zmienia zachowanie dźwigu w trakcie działania
BOOST_AUTO_TEST_CASE(Crane_ChangeStrategy_BehaviorChanges) {
    Crane crane(freePlace());
    crane.stackAt(0).take(makeContainer(1, 100, 30));   // dolny wytrzyma tylko 30
    crane.backward(1);
    loadContainerOnCrane(crane, makeContainer(2, 50, 0));   // nowy waży 50
    crane.forward(2);                                        // nad stosem 0

    BOOST_CHECK(crane.canPutDown());                         // FreePlace: jest miejsce
    crane.changeStrategy(std::make_shared<CheckPlaceAndWeightStrategy>());
    BOOST_CHECK(!crane.canPutDown());                        // PlaceAndWeight: dół za słaby
    BOOST_CHECK_THROW(crane.putDown(), std::logic_error);
}

// Test 33: strategia wagowa pozwala położyć kontener na wytrzymałym stosie
BOOST_AUTO_TEST_CASE(Crane_PlaceAndWeightStrategy_StrongStackAllowsPutDown) {
    Crane crane(std::make_shared<CheckPlaceAndWeightStrategy>());
    crane.stackAt(0).take(makeContainer(1, 100, 100));
    crane.backward(1);
    loadContainerOnCrane(crane, makeContainer(2, 50, 0));
    crane.forward(2);
    BOOST_CHECK(crane.canPutDown());
    crane.putDown();
    BOOST_CHECK_EQUAL(crane.stackAt(0).getSize(), 2);
}

BOOST_AUTO_TEST_SUITE_END()