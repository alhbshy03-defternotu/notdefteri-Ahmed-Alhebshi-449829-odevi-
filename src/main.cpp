#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

using okul::NotDefteri;

namespace {

int sayiOku() {
    int x = -1;
    while (!(std::cin >> x)) {  // sayi yerine harf girilirse
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Lütfen bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return x;
}

double puanOku(const std::string& soru) {
    std::cout << soru;
    double x = -1;
    while (!(std::cin >> x) || x < 0 || x > 100) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "0-100 arası bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return x;
}

std::string satirOku(const std::string& soru) {
    std::cout << soru;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

void notGir(NotDefteri& defter) {
    std::string no = satirOku("Öğrenci no: ");
    std::string kod = satirOku("Ders kodu: ");
    okul::DersKaydi& kayit = defter.kayit(no, kod);
    std::cout << "Tür (1 Sınav, 2 Ödev, 3 Proje): ";
    int tur = sayiOku();
    std::string ad = satirOku("Değerlendirme adı: ");
    double agirlik = puanOku("Ağırlık (%): ");
    if (tur == 1) {
        kayit += std::make_unique<okul::Sinav>(ad, agirlik, puanOku("Puan: "));
    } else if (tur == 2) {
        double ham = puanOku("Ham puan: ");
        std::cout << "Gecikme (gün): ";
        kayit += std::make_unique<okul::Odev>(ad, agirlik, ham, sayiOku());
    } else if (tur == 3) {
        double rapor = puanOku("Rapor puanı: ");
        kayit += std::make_unique<okul::Proje>(ad, agirlik, rapor, puanOku("Sunum puanı: "));
    } else {
        std::cout << "Geçersiz tür.\n";
        return;
    }
    std::cout << "Not girildi.\n";
}

void dersRaporu(const NotDefteri& defter) {
    okul::DersRaporu r = defter.dersRaporu(satirOku("Ders kodu: "));
    if (r.ogrenciSayisi == 0) {
        std::cout << "Bu derste henüz not yok.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(1)
              << "Öğrenci sayısı: " << r.ogrenciSayisi << '\n'
              << "Ortalama: " << r.ortalama << '\n'
              << "En yüksek: " << r.enYuksek << '\n'
              << "En düşük: " << r.enDusuk << '\n';
}

}  // namespace

int main() {
    NotDefteri defter;
    while (true) {
        std::cout << "\n====== NotDefteri ======\n"
                  << "1) Öğrenci ekle 2) Ders tanımla 3) Derse kaydet\n"
                  << "4) Not gir 5) Karne göster 6) Ders raporu\n"
                  << "7) Örnek veri yükle 0) Çıkış\n"
                  << "Seçiminiz: ";
        int secim = sayiOku();
        if (secim == 0) break;
        try {
            if (secim == 1) {
                std::string no = satirOku("Öğrenci no: ");
                std::string ad = satirOku("Ad: ");
                std::string soyad = satirOku("Soyad: ");
                defter.ogrenciEkle(okul::Ogrenci(no, ad, soyad));
                std::cout << "Öğrenci eklendi.\n";
            } else if (secim == 2) {
                std::string kod = satirOku("Ders kodu: ");
                std::string ad = satirOku("Ders adı: ");
                std::cout << "Kredi: ";
                defter.dersEkle(kod, ad, sayiOku());
                std::cout << "Ders tanımlandı.\n";
            } else if (secim == 3) {
                std::string no = satirOku("Öğrenci no: ");
                defter.derseKaydet(no, satirOku("Ders kodu: "));
                std::cout << "Kayıt yapıldı.\n";
            } else if (secim == 4) {
                notGir(defter);
            } else if (secim == 5) {
                defter.karne(satirOku("Öğrenci no: ")).yazdir(std::cout);
            } else if (secim == 6) {
                dersRaporu(defter);
            } else if (secim == 7) {
                defter.ornekVeriEkle();
                std::cout << "Örnek veri yüklendi.\n";
            } else {
                std::cout << "Geçersiz seçim.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Hata: " << e.what() << '\n';
        }
    }
    return 0;
}
