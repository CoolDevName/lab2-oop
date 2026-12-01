#include "Infantry.h"
#include <algorithm>

void Swordsman::move(int dx, int dy, int maxW, int maxH) {
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

std::unique_ptr<Unit> Swordsman::clone() const {
    return std::make_unique<Swordsman>(*this);
}

void Spearman::move(int dx, int dy, int maxW, int maxH) {
    int nx = x() + dx;
    int ny = y() + dy;
    if (nx < 0) nx = 0;
    if (nx >= maxW) nx = maxW - 1;
    if (ny < 0) ny = 0;
    if (ny >= maxH) ny = maxH - 1;
    setPosition(nx, ny);
}

std::unique_ptr<Unit> Spearman::clone() const {
    return std::make_unique<Spearman>(*this);
}