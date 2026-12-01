#include "NeutralObject.h"
#include "Unit.h"
#include "Base.h"
#include "AltarStrategies.h"
#include <iostream>

using namespace std;

void TreasureChest::interact(Unit& unit, Base& base) {
    cout << unit.name() << " открыл сундук.\n";
    base.addResources(100);
}

void Trap::interact(Unit& unit, Base& base) {
    (void)base;
    cout << unit.name() << " наступил на ловушку.\n";
    unit.takeDamage(30);
}

void EnergySource::interact(Unit& unit, Base& base) {
    (void)base;
    cout << unit.name() << " восстановил здоровье.\n";
    unit.heal(20);
}

void Altar::interact(Unit& unit, Base& base) {
    (void)base;
    cout << "Алтарь активирован для " << unit.name() << ".\n";
    if (unit.type().find("Infantry") != string::npos) {
        InfantryBoost boost; boost.apply(unit);
    }
    else if (unit.type().find("Archer") != string::npos) {
        ArcherBoost boost; boost.apply(unit);
    }
}