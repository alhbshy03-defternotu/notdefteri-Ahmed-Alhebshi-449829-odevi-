#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "ders_kaydi.hpp"
#include "ogrenci.hpp"

namespace okul {

class Karne {
public:
    explicit Karne(const Ogrenci* ogrenci) : ogrenci_(ogrenci) {}

    const Ogrenci& ogrenci() const { return *ogrenci_; }
    DersKaydi& kaydet(std::shared_ptr<const DersTanimi> ders);
    DersKaydi* kayitBul(const std::string& dersKodu) const;
    double gano() const;
    void yazdir(std::ostream& os) const;

private:
    const Ogrenci* ogrenci_;
    std::vector<std::unique_ptr<DersKaydi>> kayitlar_;
};

}  // namespace okul
