#include "ders_kaydi.hpp"

namespace okul {

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0;
    }
    return toplam;
}

double DersKaydi::agirlikToplami() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) toplam += d->agirlik();
    return toplam;
}

}  // namespace okul
