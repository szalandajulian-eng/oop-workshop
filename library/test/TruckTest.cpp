//
// Created by Julian Szałanda-Ośniecki on 10/12/2026.
//

#include <boost/test/unit_test.hpp>
#include "Truck.h"
#include <stdexcept>

BOOST_AUTO_TEST_SUITE(TruckTestSuite)

BOOST_AUTO_TEST_CASE(testTruck_newTruck_shouldBeEmpty) {
    Truck truck;
    BOOST_REQUIRE_EQUAL(truck.getSize(), 0);
    BOOST_REQUIRE_EQUAL(truck.getCapacity(), TRUCK_CAPACITY);
    BOOST_CHECK(truck.canTake());
    BOOST_CHECK(!truck.canGive());
}

BOOST_AUTO_TEST_CASE(testTruck_takeTwo_shouldBeFull) {
    Truck truck;
    truck.take(Container(1));
    truck.take(Container(2));
    BOOST_REQUIRE_EQUAL(truck.getSize(), 2);
    BOOST_CHECK(!truck.canTake());
    BOOST_CHECK(truck.canGive());
}

BOOST_AUTO_TEST_CASE(testTruck_takeWhenFull_exceptionThrown) {
    Truck truck;
    truck.take(Container(1));
    truck.take(Container(2));
    BOOST_CHECK_THROW(truck.take(Container(3)), std::out_of_range);
    BOOST_CHECK_EQUAL(truck.getSize(), 2);
}

BOOST_AUTO_TEST_CASE(testTruck_give_shouldReturnLastTaken) {
    Truck truck;
    truck.take(Container(1));
    truck.take(Container(2));
    Container c = truck.give();
    BOOST_REQUIRE_EQUAL(c.getNumber(), 2);
    BOOST_REQUIRE_EQUAL(truck.getSize(), 1);
}

BOOST_AUTO_TEST_CASE(testTruck_giveFromEmpty_exceptionThrown) {
    Truck truck;
    BOOST_CHECK_THROW(truck.give(), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(testTruck_at_shouldMatchOrderOfLoading) {
    Truck truck;
    truck.take(Container(1));
    truck.take(Container(2));
    BOOST_REQUIRE_EQUAL(truck.at(0).getNumber(), 1);
    BOOST_REQUIRE_EQUAL(truck.at(1).getNumber(), 2);
}

BOOST_AUTO_TEST_CASE(testTruck_atOutOfRange_exceptionThrown) {
    Truck truck;
    truck.take(Container(1));
    BOOST_CHECK_THROW(truck.at(1), std::out_of_range);
    BOOST_CHECK_THROW(truck.at(-1), std::out_of_range);
}

BOOST_AUTO_TEST_SUITE_END()