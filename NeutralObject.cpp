#include "NeutralObject.h"
#include "Unit.h"
#include <iostream>

using namespace std;

void TreasureChest::interact(Unit& unit) {
    cout << unit.name() << " открыл сундук и получил 100 ресурсов!\n";
}

void Trap::interact(Unit& unit) {
    cout << unit.name() << " наступил на ловушку и получил 30 урона!\n";
    unit.takeDamage(30);
}

void EnergySource::interact(Unit& unit) {
    cout << unit.name() << " восстановил здоровье в источнике ( +20 HP )\n";
    unit.heal(20);
}