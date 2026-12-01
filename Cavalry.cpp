#include "Cavalry.h"
#include <algorithm>

void Cataphract::move(int dx, int dy, int maxW, int maxH) {
    int nx = x() + 2 * dx;
    int ny = y() + 2 * dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

std::unique_ptr<Unit> Cataphract::clone() const {
    return std::make_unique<Cataphract>(*this);
}

void HorseArcher::move(int dx, int dy, int maxW, int maxH) {
    int nx = x() + 2 * dx;
    int ny = y() + 2 * dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

std::unique_ptr<Unit> HorseArcher::clone() const {
    return std::make_unique<HorseArcher>(*this);
}