#include "Archer.h"
#include <algorithm>

void LightArcher::move(int dx, int dy, int maxW, int maxH) {
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

std::unique_ptr<Unit> LightArcher::clone() const {
    return std::make_unique<LightArcher>(*this);
}

void HeavyArcher::move(int dx, int dy, int maxW, int maxH) {
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

std::unique_ptr<Unit> HeavyArcher::clone() const {
    return std::make_unique<HeavyArcher>(*this);
}