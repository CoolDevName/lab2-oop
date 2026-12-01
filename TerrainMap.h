#pragma once
#include "Terrain.h"
#include "NeutralObject.h"
#include <vector>
#include <map>
#include <iostream>
#include "Base.h"

using namespace std;

class TerrainMap {
private:
    int width, height;
    vector<vector<Terrain*>> grid;
    map<pair<int, int>, NeutralObject*> neutralObjects;

public:
    TerrainMap(int w, int h) : width(w), height(h) {
        grid.resize(height, vector<Terrain*>(width, new Plain()));
    }

    void setTerrain(int x, int y, Terrain* terrain) { grid[y][x] = terrain; }
    Terrain* getTerrain(int x, int y) { return grid[y][x]; }

    void addNeutralObject(int x, int y, NeutralObject* obj) {
        neutralObjects[{x, y}] = obj;
    }

    NeutralObject* getNeutralObjectAt(int x, int y) {
        auto it = neutralObjects.find({ x, y });
        return (it != neutralObjects.end()) ? it->second : nullptr;
    }

    void draw(Base& base) {
        cout << "\nИгровое поле\n";
        cout << "X";
        for (int x = 0; x < width; ++x) cout << " X";
        cout << " X\n";

        for (int y = 0; y < height; ++y) {
            cout << "X";
            for (int x = 0; x < width; ++x) {
                char symbol = ' ';

                Unit* u = base.getUnitAt(x, y);
                if (u) {
                    if (!u->isAlive()) {
                        symbol = 'X';
                    }
                    else {
                        string t = u->type();
                        if (t == "Infantry/Swordsman") symbol = 'S';
                        else if (t == "Infantry/Spearman") symbol = 'P';
                        else if (t == "Archer/Light") symbol = 'L';
                        else if (t == "Archer/Heavy") symbol = 'H';
                        else if (t == "Cavalry/Cataphract") symbol = 'C';
                        else if (t == "Cavalry/HorseArcher") symbol = 'A';
                    }
                }
                else if (auto* obj = getNeutralObjectAt(x, y)) {
                    if (dynamic_cast<TreasureChest*>(obj)) symbol = 'T';
                    else if (dynamic_cast<Trap*>(obj)) symbol = '%';
                    else if (dynamic_cast<EnergySource*>(obj)) symbol = 'E';
                    else if (dynamic_cast<Altar*>(obj)) symbol = 'A';
                }
                else {
                    Terrain* t = getTerrain(x, y);
                    if (dynamic_cast<Forest*>(t)) symbol = '*';
                    else if (dynamic_cast<Swamp*>(t)) symbol = '~';
                    else if (dynamic_cast<Mountain*>(t)) symbol = '^';
                    else if (dynamic_cast<Plain*>(t)) symbol = '.';
                }
                cout << " " << symbol;
            }
            cout << " X\n";
        }

        cout << "X";
        for (int x = 0; x < width; ++x) cout << " X";
        cout << " X\n\n";
        cout << "Легенда: .-Равнины, ~-Болото, *-Лес, ^-Горы, S-Мечник, P-Копейщик, L-Лучник, H-Тяж.Лучник, C-Тяж.Кавалерия, A-Конный лучник, X-Мертвый юнит, T-Сундук, %-Ловушка.\n\n";
    }
};
