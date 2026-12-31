#include "karne.hpp"

#include <iomanip>

#include "not_hesap.hpp"

namespace okul {

DersKaydi& Karne::kaydet(std::shared_ptr<const DersTanimi> ders) {
    kayitlar_.push_back(std::make_unique<DersKaydi>(std::move(ders)));
    return *kayitlar_.back();
}

DersKaydi* Karne::kayitBul(const std::string& dersKodu) const {
    for (const auto& k : kayitlar_) {
        if (k->ders().kod == dersKodu) return k.get();
    }
    return nullptr;
}

double Karne::gano() const {
    double toplam = 0;
    int kredi = 0;
    for (const auto& k : kayitlar_) {
        if (k->bilesenler().empty()) continue;  // notu yoksa gecme
        toplam += harfKatsayisi(harfNotu(k->ortalama())) * k->ders().kredi;
        kredi += k->ders().kredi;
    }
    return kredi == 0 ? 0 : toplam / kredi;
}

void Karne::yazdir(std::ostream& os) const {
    os << std::fixed << std::setprecision(1);
    os << "--- Karne: " << ogrenci_->ad() << ' ' << ogrenci_->soyad()
       << " (" << ogrenci_->no() << ") ---\n";
    for (const auto& k : kayitlar_) {
        os << k->ders() << '\n';
        for (const auto& d : k->bilesenler()) {
            os << d->tur() << "  " << d->ad() << "  %" << static_cast<int>(d->agirlik())
               << "  " << d->puan();
            if (!d->detay().empty()) os << ' ' << d->detay();
            os << '\n';
        }
        os << "Ortalama: " << yuvarla2(k->ortalama()) << "  Harf: "
           << harfNotu(k->ortalama()) << '\n';
        if (yuvarla2(k->agirlikToplami()) != 100) {
            os << "UYARI: ağırlık toplamı %" << k->agirlikToplami() << " (100 olmalı)\n";
        }
    }
    os << std::setprecision(2) << "GANO: " << gano() << '\n';
}

}  // namespace okul
