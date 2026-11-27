#include <cmath>
#include <iostream>
#include <stdexcept>

#include "MovingAverage.h"
#include "PriceSimulator.h"

static int failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << "FAILED: " #cond " (line " << __LINE__ << ")\n";    \
            ++failures;                                                      \
        }                                                                    \
    } while (0)

void testMovingAverage() {
    MovingAverage ma(3);
    CHECK(!ma.ready());
    ma.add(10.0);
    ma.add(20.0);
    CHECK(!ma.ready());
    double v = ma.add(30.0);
    CHECK(ma.ready());
    CHECK(std::fabs(v - 20.0) < 1e-9);
    v = ma.add(40.0);  // window is now 20, 30, 40
    CHECK(std::fabs(v - 30.0) < 1e-9);
}

void testMovingAverageInvalidWindow() {
    bool thrown = false;
    try {
        MovingAverage ma(0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    CHECK(thrown);
}

void testSimulatorIsDeterministic() {
    PriceSimulator a("TEST", 100.0, 0.01, 7);
    PriceSimulator b("TEST", 100.0, 0.01, 7);
    for (int i = 0; i < 100; ++i) {
        Tick ta = a.next();
        Tick tb = b.next();
        CHECK(ta.price == tb.price);
        CHECK(ta.quantity == tb.quantity);
    }
}

void testSimulatorInvariants() {
    PriceSimulator sim("TEST", 50.0, 0.05, 123);
    for (int i = 1; i <= 1000; ++i) {
        Tick t = sim.next();
        CHECK(t.seq == static_cast<std::uint64_t>(i));
        CHECK(t.price >= 0.01);
        CHECK(t.quantity >= 1 && t.quantity <= 500);
        CHECK(t.symbol == "TEST");
    }
}

void testMovingAverageEmpty() {
    MovingAverage ma(3);
    CHECK(!ma.ready());
    CHECK(std::fabs(ma.value() - 0.0) < 1e-9);
}

int main() {
    testMovingAverage();
    testMovingAverageInvalidWindow();
    testSimulatorIsDeterministic();
    testSimulatorInvariants();
    testMovingAverageEmpty();
    
    if (failures == 0) {
        std::cout << "All tests passed\n";
        return 0;
    }
    std::cerr << failures << " check(s) failed\n";
    return 1;
}