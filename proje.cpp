#include "proje.hpp"

#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik), rapor_(rapor), sunum_(sunum) {}

double Proje::puan() const { return rapor_ * 0.40 + sunum_ * 0.60; }

std::string Proje::tur() const { return "Proje"; }

}  // namespace okul
