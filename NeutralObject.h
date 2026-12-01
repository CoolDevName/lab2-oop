#pragma once
#include "Strategy.h"

using namespace std;

class NeutralObject {
protected:
    IInteractionStrategy* strategy;
public:
    NeutralObject(IInteractionStrategy* s) : strategy(s) {}
    virtual ~NeutralObject() = default;
    virtual void interact(Unit& unit) = 0;
};

class TreasureChest : public NeutralObject {
public:
    TreasureChest() : NeutralObject(nullptr) {}
    void interact(Unit& unit) override;
};

class Trap : public NeutralObject {
public:
    Trap() : NeutralObject(nullptr) {}
    void interact(Unit& unit) override;
};

class EnergySource : public NeutralObject {
public:
    EnergySource() : NeutralObject(nullptr) {}
    void interact(Unit& unit) override;
};

class Altar : public NeutralObject {
public:
    Altar(IInteractionStrategy* s) : NeutralObject(s) {}
    void interact(Unit& unit) override {
        if (strategy) strategy->apply(unit);
    }
};
