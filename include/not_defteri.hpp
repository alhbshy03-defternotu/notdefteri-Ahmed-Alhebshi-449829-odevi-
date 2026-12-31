#pragma once

#include <memory>
#include <string>
#include <vector>

#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

struct DersRaporu {
    int ogrenciSayisi = 0;
    double ortalama = 0, enYuksek = 0, enDusuk = 0;
};

class NotDefteri {
public:
    void ogrenciEkle(Ogrenci o);
    std::shared_ptr<const DersTanimi> dersEkle(std::string kod, std::string ad, int kredi);
    DersKaydi& derseKaydet(const std::string& no, const std::string& dersKodu);
    DersKaydi& kayit(const std::string& no, const std::string& dersKodu);
    const Karne& karne(const std::string& no) const;
    DersRaporu dersRaporu(const std::string& kod) const;
    void ornekVeriEkle();

    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }

private:
    Karne* karneBul(const std::string& no);
    const Karne* karneBul(const std::string& no) const;
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

    Liste<Ogrenci> ogrenciler_;
    Liste<Karne> karneler_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
};

}  // namespace okul
