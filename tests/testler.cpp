#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "ders_kaydi.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "not_hesap.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"

using namespace okul;

bool yakin(double a, double b) { return std::fabs(a - b) < 1e-9; }

void testOgrenci() {
    assert(!Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(Ogrenci("202612345", "Ayşe", "Yılmaz").gecerliMi());
    Ogrenci a("202612345", "Ayşe", "Yılmaz");
    Ogrenci b("202612345", "X", "Y");
    assert(a == b);
    std::ostringstream os;
    os << a;
    assert(os.str() == "Ayşe Yılmaz (202612345)");
}

void testPuanlar() {
    assert(yakin(Sinav("V", 40, 78).puan(), 78));
    assert(yakin(Odev("Lab", 20, 90, 1).puan(), 80));
    assert(yakin(Odev("Lab", 20, 20, 5).puan(), 0));
    assert(yakin(Proje("P", 40, 85, 90).puan(), 88));
}

void testOrtalama() {
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{"BILB2001", "YG I", 5});
    DersKaydi k(ders);
    k += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    k += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    k += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    assert(yakin(yuvarla2(k.ortalama()), 82.4));
}

void testHarfNotu() {
    assert(harfNotu(82.4) == "BB");
    assert(harfNotu(49.9) == "FF");
    assert(harfNotu(89.999999999) == "AA");
    assert(yakin(harfKatsayisi("BB"), 3.0));
}

void testListe() {
    Liste<int> l;
    assert(l.bosMu());
    for (int i = 1; i <= 3; ++i) l.ekleSona(i);
    int toplam = 0;
    for (const auto& x : l) toplam += x;
    assert(toplam == 6 && l.boyut() == 3);
}

void testKarne() {
    NotDefteri d;
    d.ornekVeriEkle();
    std::ostringstream os;
    d.karne("202612345").yazdir(os);
    assert(os.str().find("Ortalama: 82.4  Harf: BB") != std::string::npos);
    assert(os.str().find("GANO: 3.00") != std::string::npos);
}

int main() {
    testOgrenci();
    testPuanlar();
    testOrtalama();
    testHarfNotu();
    testListe();
    testKarne();
    std::cout << "Tüm testler geçti\n";
}
