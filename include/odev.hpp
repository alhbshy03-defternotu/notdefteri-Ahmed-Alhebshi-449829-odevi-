#pragma once

#include "degerlendirme.hpp"

namespace okul {

// her gec gun icin 10 puan dusuyor
class Odev : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);
    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;

private:
    double ham_;
    int gecikmeGun_;
};

}  // namespace okul
