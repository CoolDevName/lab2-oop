#include <iostream>
#include <memory>
#include <ctime>
#include "Terrain.h"
#include "TerrainProxy.h"
#include "TerrainMap.h"
#include "Base.h"
#include "Infantry.h"
#include "Archer.h"
#include "Cavalry.h"
#include "InfantryFactory.h"
#include "ArcherFactory.h"
#include "CavalryFactory.h"
#include "NeutralObject.h"
#include "AltarStrategies.h"
#include "ConsoleUtils.h"

using namespace std;

int main() {
    setupConsoleUtf8();
    srand(time(0));
    Base base(1000, 5, 50, 500);
    TerrainMap map(20, 15);

    for (int y = 0; y < 15; ++y) {
        for (int x = 0; x < 20; ++x) {
            if (x == 0 || y == 0 || x == 19 || y == 14) continue;
            int r = rand() % 10;
            if (r < 3) map.setTerrain(x, y, make_unique<Forest>());
            else if (r < 5) map.setTerrain(x, y, make_unique<Swamp>());
            else if (r < 6) map.setTerrain(x, y, make_unique<Mountain>());
        }
    }

    InfantryFactory infFactory;
    ArcherFactory arcFactory;
    CavalryFactory cavFactory;

    cout << "1) Создание юнитов через фабрики\n";
    base.createUnit(infFactory, "swordsman", 2, 2);
    base.createUnit(arcFactory, "light", 18, 2);
    base.createUnit(cavFactory, "cataphract", 18, 13);
    base.createUnit(infFactory, "swordsman", 2, 2);

    map.addNeutralObject(10, 7, make_unique<TreasureChest>());
    map.addNeutralObject(10, 11, make_unique<Trap>());
    map.addNeutralObject(6, 6, make_unique<EnergySource>());
    map.addNeutralObject(8, 8, make_unique<Altar>());
    map.draw(base);

    Unit* sword = base.getUnit(0);
    Unit* archer = base.getUnit(1);

    cout << "\n2) Ландшафт и Proxy\n";
    if (sword) {
        int dx = 3;
        int dy = 3;
        int targetX = sword->x() + dx;
        int targetY = sword->y() + dy;
        cout << "\n Мечник пытается пройти из ("<< sword->x() << "," << sword->y() << ") в (" << targetX << "," << targetY << ")\n";

        Terrain* targetTerrain = map.getTerrain(targetX, targetY);
        sword->move(dx, dy, map.getWidth(), map.getHeight(), targetTerrain);

        map.draw(base);
    }

    cout << "\n3) Взаимодействие с объектами\n";
    if (archer && sword) {
        cout << " Лучник открывает сундук:\n";
        if (auto* obj = map.getNeutralObjectAt(10, 7)) obj->interact(*archer, base);

        cout << "\n Мечник наступает на ловушку:\n";
        if (auto* obj = map.getNeutralObjectAt(10, 11)) obj->interact(*sword, base);

        cout << "\n Лучник посещает Алтарь:\n";
        if (auto* obj = map.getNeutralObjectAt(8, 8)) obj->interact(*archer, base);

        cout << "\n Мечник посещает Алтарь:\n";
        if (auto* obj = map.getNeutralObjectAt(8, 8)) obj->interact(*sword, base);
    }
    map.draw(base);

    cout << "\n4) Взаимодействие юнитов (Битва)\n";
    if (sword && archer) {
        sword->attackUnit(*archer);
    }

    cout << "\n5) Гибель и Observer\n";
    if (archer) {
        cout << " Лучник получает смертельный урон (200):\n";
        archer->takeDamage(200);
        map.draw(base);
    }

    base.removeDeadUnits();
    cout << "База удалила мертвых. Текущий лимит: " << base.getCurrentUnits() << "/5\n";
    map.draw(base);
    return 0;
}