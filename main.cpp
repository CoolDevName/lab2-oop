#include <iostream>
#include <memory>
#include "Terrain.h"
#include "TerrainProxy.h"
#include "TerrainMap.h"
#include "Base.h"
#include "Infantry.h"
#include "Archer.h"
#include "Cavalry.h"
#include "NeutralObject.h"
#include "AltarStrategies.h"
#include "ConsoleUtils.h"

using namespace std;

int main() {
    setupConsoleUtf8();
    Base base(1000, 5, 50, 500);
    TerrainMap map(20, 15);

    int forests[][2] = { { 6,2 },{ 11,2 },{ 14,2 },{ 15,2 },{ 18,2 },{ 3,3 },{ 9,3 },{ 15,3 },{ 4,4 },{ 6,4 },{ 14,4 },{ 10,5 },{ 13,5 },{ 2,6 },{ 3,6 },{ 5,6 },{ 11,6 },{ 19,7 },{ 13,8 },{ 16,8 },{ 2,9 },{ 4,9 },{ 11,9 },{ 13,9 } };
    for (auto& f : forests) map.setTerrain(f[0], f[1], new Forest());

    int swamps[][2] = { { 10,2 },{ 9,3 },{ 8,3 },{ 7,3 },{ 10,3 },{ 8,4 },{ 9,4 },{ 10,4 },{ 6,5 },{ 7,5 },{ 9,5 },{ 12,5 },{ 4,7 },{ 11,7 },{ 8,8 },{ 12,8 },{ 6,9 },{ 7,9 },{ 8,9 },{ 7,10 },{ 5,11 },{ 8,11 },{ 9,11 },{ 4,12 },{ 8,12 },{ 10,12 },{ 12,12 },{ 14,12 },{ 4,13 },{ 6,13 },{ 12,13 },{ 19,13 },{ 8,14 },{ 9,14 } };
    for (auto& s : swamps) map.setTerrain(s[0], s[1], new Swamp());

    int mountains[][2] = { { 5,2 },{ 12,2 },{ 16,2 },{ 3,3 },{ 6,3 },{ 9,4 },{ 11,4 },{ 14,5 },{ 16,5 },{ 8,6 },{ 11,6 },{ 12,6 },{ 13,6 },{ 7,7 },{ 15,7 },{ 8,8 },{ 2,9 },{ 4,9 },{ 9,9 },{ 15,9 },{ 6,10 },{ 11,10 },{ 12,10 },{ 14,10 },{ 2,11 },{ 11,11 },{ 16,11 },{ 3,12 },{ 7,12 },{ 13,12 },{ 14,12 },{ 3,13 },{ 7,13 },{ 10,13 },{ 11,13 },{ 13,13 },{ 17,13 },{ 10,14 },{ 14,14 } };
    for (auto& m : mountains) map.setTerrain(m[0], m[1], new Mountain());

    auto sword = make_unique<Swordsman>(2, 3, Health(100), Armor(20), Attack(30));
    auto archer = make_unique<LightArcher>(18, 3, Health(80), Armor(10), Attack(40));
    auto cav = make_unique<Cataphract>(18, 13, Health(150), Armor(30), Attack(50));

    base.createUnit(move(sword));
    base.createUnit(move(archer));
    base.createUnit(move(cav));

    map.addNeutralObject(10, 8, new TreasureChest());
    map.addNeutralObject(10, 12, new Trap());

    cout << "Текущие юниты на базе:\n";
    for (int i = 0; i < 3; ++i) {
        if (base.getUnit(i)) {
            cout << "  " << base.getUnit(i)->info() << "\n";
        }
    }
    cout << "\n";
    map.draw(base);
    cout << "Взаимодействие с объектами\n";
    Unit* baseSword = base.getUnit(0);
    Unit* baseArcher = base.getUnit(1);

    if (baseSword && baseArcher) {
        if (auto* obj = map.getNeutralObjectAt(10, 8)) obj->interact(*baseArcher);
        if (auto* obj = map.getNeutralObjectAt(10, 12)) obj->interact(*baseSword);

        InfantryBoost infBoost;
        ArcherBoost arcBoost;
        Altar altarForInf(&infBoost);

        cout << "Алтарь призывает пехоту\n";
        altarForInf.interact(*baseSword);
    }
    cout << "\n";

    cout << "Гибель Юнита 1\n";
    cout << " Юнит 1 (" << baseSword->type() << ") получает смертельный урон (200 ед.)\n";
    if (baseSword) {
        baseSword->takeDamage(200);
    }
    cout << "\n";

    cout << "Игровое поле после гибели Юнита 1:\n";
    map.draw(base);

    base.removeDeadUnits();

    cout << "Игровое поле после удаления мертвых юнитов\n";
    map.draw(base);
    return 0;
}