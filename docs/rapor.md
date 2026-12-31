---
title: "NotDefteri — Öğrenci Not Yönetim Sistemi"
subtitle: "YG I (BILB2001) Dönem Projesi Raporu · Proje 1"
author: "Ahmed Mahmood Ahmed Alhebshi (449829)"
lang: tr
---

# 1. Problem ve kapsam

NotDefteri; öğrencileri, dersleri ve değerlendirmeleri bellekte tutan bir C++20 konsol uygulamasıdır. Değerlendirme türleri:

- **Sınav:** puan = ham puan.
- **Ödev:** gecikme günü başına 10 puan kırılır, puan 0'ın altına inmez.
- **Proje:** rapor %40 + sunum %60.

Ders ortalaması ağırlıklı toplamdır. Ortalama harf notuna (AA 90+ … FD 50+, FF) çevrilir, GANO kredi ağırlıklı 4'lük sistemle hesaplanır. Menü: öğrenci ekle, ders tanımla, derse kaydet, not gir, karne, ders raporu, örnek veri yükle. Ek puan maddeleri yapılmamıştır.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# 2. Sınıf diyagramı

![](sinif-diyagrami.png){width=90%}

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# 3. Tasarım kararları

**Kalıtım:** `Degerlendirme` saf sanal `puan()` ve `tur()` içeren soyut bir tabandır; `Sinav`, `Odev`, `Proje` kendi kuralını yazar. Tabanda sanal yıkıcı vardır, böylece `unique_ptr<Degerlendirme>` üzerinden silme doğru çalışır. Değerlendirmeler `vector<unique_ptr<Degerlendirme>>` içinde tutulur; `vector<Degerlendirme>` soyut taban yüzünden derlenmez ve dilimlemeye yol açardı.

**Sahiplik:**

| İlişki | Seçim | Neden |
|---|---|---|
| DersKaydi → DersTanimi | `shared_ptr<const DersTanimi>` | Ders tanımı tüm kayıtlarda ortaktır, kopyalanmaz. |
| DersKaydi → Degerlendirme | `unique_ptr` | Not yalnız o öğrenciye aittir. |
| Karne → DersKaydi | `unique_ptr` | Vektör büyüse de döndürülen referans geçerli kalır. |
| Karne → Ogrenci | `const Ogrenci*` | Gözlemci; sahibi NotDefteri'nin listesidir. |

Kodda `new` / `delete` yoktur.

**Kompozisyon:** `NotDefteri` öğrencileri, karneleri ve dersleri içerir. Menü (`main.cpp`) yalnız girişi okur; iş kuralları sınıflardadır. Hatalı işlemler `std::runtime_error` ile bildirilir ve menüde yakalanır.

**Operatörler:** `Ogrenci` için `==` ve `<=>` yalnız numarayı karşılaştırır; `<<` "Ayşe Yılmaz (202612345)" yazar. `DersKaydi` için `+=` değerlendirme ekler.

**Yuvarlama:** Harf notundan önce ortalama iki ondalığa yuvarlanır (`std::round(x*100)/100`), böylece 89.99999999 "AA" olur.

# 4. Şablon kap ve yineleyici

`Liste<T>` tek bağlı bir listedir. Düğümler `unique_ptr` ile zincirlenir, `son_` gözlemci işaretçisi `ekleSona`'yı O(1) yapar. `ListeYineleyici` ve `const` sürümü `*`, `++`, `!=` sunar; `end()` `nullptr` konumudur. Böylece `for (const auto& o : ogrenciler)` çalışır. Liste kopyalanamaz (kopya işlemleri `= delete`); düğümler `unique_ptr` sayesinde otomatik silinir.

# 5. Testler

`tests/testler.cpp` (`<cassert>`, `ctest`): öğrenci doğrulama ve operatörler, üç türün puanı (`Odev(90, 1 gün) = 80`, cezanın 0'da durması, `Proje = 88`), elle hesaplanan ortalama 82.4, harf notu sınırları, `Liste<T>` (boş liste, gezinme), örnek verinin karnesi (BB, GANO 3.00). Proje g++ 13 ve clang++ 18 ile `-Wall -Wextra` altında uyarısız derlenir; sanitizer'lı derlemede bulgu yoktur.

**Bilinen eksikler:** öğrenci/ders silme ve not düzeltme yoktur.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# 6. Örnek çalıştırma

```
====== NotDefteri ======
1) Öğrenci ekle 2) Ders tanımla 3) Derse kaydet
4) Not gir 5) Karne göster 6) Ders raporu
7) Örnek veri yükle 0) Çıkış
Seçiminiz: 5
Öğrenci no: 202612345
--- Karne: Ayşe Yılmaz (202612345) ---
BILB2001 Yazılım Geliştirme I (5 kredi)
Sınav  Ara Sınav  %40  78.0
Ödev  Lab Ödevleri  %20  80.0 (ham 90, 1 gün gecikme)
Proje  Dönem Projesi  %40  88.0
Ortalama: 82.4  Harf: BB
GANO: 3.00
Seçiminiz: 6
Ders kodu: BILB2001
Öğrenci sayısı: 3
Ortalama: 77.3
En yüksek: 92.8
En düşük: 56.8
```

Elle kontrol: 78 × 0.40 + 80 × 0.20 + 88 × 0.40 = 31.2 + 16 + 35.2 = 82.4 → BB → 3.00.

# 7. İş bölümü

Proje tek kişilik olarak hazırlanmıştır. Tasarım, kodlama, testler, rapor, UML diyagramı ve demo videosunun tamamı Ahmed Mahmood Ahmed Alhebshi (449829) tarafından yapılmıştır.

# 8. Kaynaklar ve YZ kullanımı

Kaynaklar: ders notları, dönem projeleri belgesindeki yol haritası, cppreference.com.

| Araç | Ne için | Nasıl doğrulandı |
|---|---|---|
| Claude | Kod taslağı ve testler | Derlendi, uyarısız; testler ve örnek çıktı kontrol edildi |
