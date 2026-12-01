#pragma once
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <utility>
#include "Health.h"
#include "Armor.h"
#include "Attack.h"
#include "Observer.h"

using namespace std;

class Unit : public IObservable {
protected:
    int x_, y_;
    Health health_;
    Armor armor_;
    Attack attack_;
    string name_;
    int id_;
    vector<IObserver*> observers;
    static int global_id;

    void setPosition(int x, int y) { x_ = x; y_ = y; }

public:
    Unit(string name, int x, int y, Health h, Armor a, Attack atk);

    virtual ~Unit() = default;

    virtual void move(int dx, int dy, int maxW, int maxH) = 0;
    virtual string type() const = 0;
    virtual unique_ptr<Unit> clone() const = 0;

    int x() const { return x_; }
    int y() const { return y_; }
    int getId() const { return id_; }
    const string& name() const { return name_; }

    bool isAlive() const { return !health_.isZero(); }

    void takeDamage(int dmg) {
        health_.decrease(armor_.reduceDamage(dmg));
        UnitEvent ev{ "Damaged", id_, dmg };
        notify(ev);

        if (health_.isZero()) {
            UnitEvent dest{ "Destroyed", id_, 0 };
            notify(dest);
        }
    }

    void heal(int amount) { health_.increase(amount); }
    void buffArmor(int amount) { (void)amount; }

    void subscribe(IObserver* obs) override { observers.push_back(obs); }
    void unsubscribe(IObserver* obs) override {
        observers.erase(remove(observers.begin(), observers.end(), obs), observers.end());
    }
    void notify(const UnitEvent& event) override {
        for (auto* obs : observers) obs->onUnitEvent(event);
    }

    string info() const;
};