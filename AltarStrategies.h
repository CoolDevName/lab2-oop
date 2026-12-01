#pragma once
#include "Strategy.h"
#include "Unit.h"
#include <iostream>

using namespace std;

class InfantryBoost : public IInteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "Алтарь дает +10 к броне для " << unit.info() << "\n";
    }
};

class ArcherBoost : public IInteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "Алтарь дает +15 к атаке для " << unit.info() << "\n";
    }
};

class CavalryBoost : public IInteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "Алтарь лечит конницу на 20 HP: " << unit.info() << "\n";
    }
};
