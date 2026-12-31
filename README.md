# NotDefteri — Öğrenci Not Yönetim Sistemi

YG I (BILB2001) dönem projesi, Proje 1. Öğrenci, ders ve değerlendirmeleri tutar; sınav, ödev (gecikme cezalı) ve projeyi kendi kuralıyla puanlar, ağırlıklı ortalama, harf notu ve GANO hesaplar.

**Hazırlayan:** Ahmed Mahmood Ahmed Alhebshi (449829)

## Derleme ve çalıştırma

macOS / Linux:

```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

Windows (Visual Studio 2022):

```bat
cmake -S . -B build
cmake --build build --config Debug
chcp 65001
build\Debug\uygulama.exe
ctest --test-dir build -C Debug
```

## Örnek veri

Menüde **7) Örnek veri yükle** iki ders ve üç öğrenci ekler. `5) Karne göster` → `202612345` ödevdeki örnek çıktıyı verir (Ortalama 82.4, BB, GANO 3.00).

## Tamamlanan ek puan maddeleri

Yok.

## Demo videosu

_Bağlantı ekleyin_
