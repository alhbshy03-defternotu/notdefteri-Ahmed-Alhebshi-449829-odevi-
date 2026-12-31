#include "not_defteri.hpp"

#include <stdexcept>

#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace okul {

void NotDefteri::ogrenciEkle(Ogrenci o) {
    if (!o.gecerliMi()) throw std::runtime_error("Geçersiz öğrenci (numara 9 haneli olmalı, ad boş olamaz)");
    if (karneBul(o.no())) throw std::runtime_error("Bu numara zaten kayıtlı");
    const Ogrenci& eklenen = ogrenciler_.ekleSona(std::move(o));
    karneler_.ekleSona(Karne(&eklenen));
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string kod, std::string ad, int kredi) {
    if (kod.empty() || ad.empty() || kredi <= 0) throw std::runtime_error("Geçersiz ders bilgisi");
    if (dersBul(kod)) throw std::runtime_error("Bu ders zaten tanımlı");
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{std::move(kod), std::move(ad), kredi});
    dersler_.push_back(ders);
    return ders;
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no, const std::string& dersKodu) {
    Karne* k = karneBul(no);
    if (!k) throw std::runtime_error("Öğrenci bulunamadı");
    auto ders = dersBul(dersKodu);
    if (!ders) throw std::runtime_error("Ders bulunamadı");
    if (k->kayitBul(dersKodu)) throw std::runtime_error("Öğrenci bu derse zaten kayıtlı");
    return k->kaydet(ders);
}

DersKaydi& NotDefteri::kayit(const std::string& no, const std::string& dersKodu) {
    Karne* k = karneBul(no);
    if (!k) throw std::runtime_error("Öğrenci bulunamadı");
    DersKaydi* d = k->kayitBul(dersKodu);
    if (!d) throw std::runtime_error("Öğrenci bu derse kayıtlı değil");
    return *d;
}

const Karne& NotDefteri::karne(const std::string& no) const {
    const Karne* k = karneBul(no);
    if (!k) throw std::runtime_error("Öğrenci bulunamadı");
    return *k;
}

DersRaporu NotDefteri::dersRaporu(const std::string& kod) const {
    if (!dersBul(kod)) throw std::runtime_error("Ders bulunamadı");
    DersRaporu r;
    double toplam = 0;
    for (const auto& k : karneler_) {
        const DersKaydi* d = k.kayitBul(kod);
        if (!d || d->bilesenler().empty()) continue;
        double o = d->ortalama();
        if (r.ogrenciSayisi == 0 || o > r.enYuksek) r.enYuksek = o;
        if (r.ogrenciSayisi == 0 || o < r.enDusuk) r.enDusuk = o;
        toplam += o;
        ++r.ogrenciSayisi;
    }
    if (r.ogrenciSayisi > 0) r.ortalama = toplam / r.ogrenciSayisi;
    return r;
}

void NotDefteri::ornekVeriEkle() {
    dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    dersEkle("MATB1001", "Matematik I", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    DersKaydi& k = derseKaydet("202612345", "BILB2001");
    k += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    k += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    k += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);

    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
    DersKaydi& m1 = derseKaydet("202612346", "BILB2001");
    m1 += std::make_unique<Sinav>("Ara Sınav", 40, 92);
    m1 += std::make_unique<Odev>("Lab Ödevleri", 20, 95, 0);
    m1 += std::make_unique<Proje>("Dönem Projesi", 40, 90, 94);
    DersKaydi& m2 = derseKaydet("202612346", "MATB1001");
    m2 += std::make_unique<Sinav>("Vize", 40, 85);
    m2 += std::make_unique<Sinav>("Final", 60, 88);

    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Demir"));
    DersKaydi& z = derseKaydet("202612347", "BILB2001");
    z += std::make_unique<Sinav>("Ara Sınav", 40, 65);
    z += std::make_unique<Odev>("Lab Ödevleri", 20, 70, 3);
    z += std::make_unique<Proje>("Dönem Projesi", 40, 60, 55);
}

Karne* NotDefteri::karneBul(const std::string& no) {
    for (auto& k : karneler_) {
        if (k.ogrenci().no() == no) return &k;
    }
    return nullptr;
}

const Karne* NotDefteri::karneBul(const std::string& no) const {
    for (const auto& k : karneler_) {
        if (k.ogrenci().no() == no) return &k;
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) return d;
    }
    return nullptr;
}

}  // namespace okul
