#include "not_hesap.hpp"

#include <cmath>

namespace okul {

namespace {
struct Esik {
    double alt;
    const char* harf;
    double katsayi;
};

const Esik TABLO[] = {{90, "AA", 4.0}, {85, "BA", 3.5}, {80, "BB", 3.0},
                      {75, "CB", 2.5}, {70, "CC", 2.0}, {65, "DC", 1.5},
                      {60, "DD", 1.0}, {50, "FD", 0.5}};
}  // namespace

double yuvarla2(double x) { return std::round(x * 100) / 100; }

std::string harfNotu(double ortalama) {
    double x = yuvarla2(ortalama);  // 89.9999 gibi degerler icin
    for (const auto& e : TABLO) {
        if (x >= e.alt) return e.harf;
    }
    return "FF";
}

double harfKatsayisi(const std::string& harf) {
    for (const auto& e : TABLO) {
        if (harf == e.harf) return e.katsayi;
    }
    return 0.0;
}

}  // namespace okul
