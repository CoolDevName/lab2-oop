#pragma once
#include "Strategy.h"
#include <string>
using namespace std;

class Unit; class Base;

class NeutralObject {
protected:
    IInteractionStrategy* strategy;
public:
    NeutralObject(IInteractionStrategy* s = nullptr) : strategy(s) {}
    virtual ~NeutralObject() = default;
    virtual void interact(Unit& unit, Base& base) = 0;
};

class TreasureChest : public NeutralObject { public: void interact(Unit& unit, Base& base) override; };
class Trap : public NeutralObject { public: void interact(Unit& unit, Base& base) override; };
class EnergySource : public NeutralObject { public: void interact(Unit& unit, Base& base) override; };
class Altar : public NeutralObject { public: void interact(Unit& unit, Base& base) override; };