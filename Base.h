#pragma once
#include "Observer.h"
#include "Unit.h"
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

class Base : public IObserver {
private:
    int health;
    int maxUnits;
    int defenseLevel;
    int resources;
    int currentUnitsCount;
    vector<unique_ptr<Unit>> units;

public:
    Base(int hp, int maxU, int def, int res)
        : health(hp), maxUnits(maxU), defenseLevel(def), resources(res), currentUnitsCount(0) {
    }

    Unit* getUnit(size_t index) {
        if (index < units.size()) {
            return units[index].get();
        }
        return nullptr;
    }

    Unit* getUnitAt(int x, int y) {
        for (auto& u : units) {
            if (u->x() == x && u->y() == y) return u.get();
        }
        return nullptr;
    }

    void removeDeadUnits() {
        units.erase(remove_if(units.begin(), units.end(),
            [](const unique_ptr<Unit>& u) { return !u->isAlive(); }),
            units.end());
    }

    void onUnitEvent(const UnitEvent& event) override {
        if (event.type == "Destroyed") {
            currentUnitsCount--;
            cout << "Получено уведомление: Юнит " << event.unitId << " погиб. Лимит освобожден.\n";
        }
        else if (event.type == "Damaged") {
            cout << "Получено уведомление: Юнит " << event.unitId << " получил урон " << event.damage << "\n";
        }
    }

    bool createUnit(unique_ptr<Unit> unit) {
        if (currentUnitsCount >= maxUnits) {
            cout << "Ошибка: Превышен лимит юнитов!\n";
            return false;
        }
        if (unit) {
            unit->subscribe(this);
            currentUnitsCount++;
            cout << "Создан юнит. Текущий лимит: " << currentUnitsCount << "/" << maxUnits << "\n";
            units.push_back(move(unit));
            return true;
        }
        return false;
    }

    int getResourceAmount() const { return resources; }
    void addResources(int amount) { resources += amount; }
};
