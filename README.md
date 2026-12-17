# Malzeme Laboratuvarı Isıl Deney Simülasyonu

Bu proje, **Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü** *Algoritmalar ve Programlama* dersi (2026-2027 Güz Dönemi) kapsamında geliştirilmiştir. Bir malzeme mühendisinin laboratuvar ortamında 8 farklı malzeme üzerinde 9 temel ısıl deneyi simüle etmesini sağlayan konsol tabanlı bir C uygulamasıdır.

---

## Proje Özellikleri

Program açıldığında mühendisin adı ve laboratuvar sicil numarası alınır. Ardından sunulan menüden seçilen her deney, 8 farklı malzeme için ayrı ayrı hesaplanır ve **"Deney Tutanağı"** formatında listelenir. Her deney sonunda en yüksek ve en düşük sonucu veren malzeme ayrıca raporlanır.

### Desteklenen Deneyler
1. **Isı Miktarı Deneyi:** 
2. **Sıcaklık Değişimi Deneyi:** 
3. **Kütle Ölçüm Deneyi:** 
4. **Isı Sığası Deneyi:** 
5. **Boyca Uzama Deneyi:** 
6. **Hacimce Genleşme Deneyi:** 
7. **Isı İletimi Deneyi (Fourier Yasası):** 
8. **Isıtıcı Süresi Deneyi:** 
9. **Isıl Denge (Kalorimetre) Deneyi:**
---

## Kullanılan Malzeme Verileri

Simülasyonda oda sıcaklığı yaklaşık değerleriyle aşağıdaki 8 malzeme paralel dizilerde tutulmuştur ($c_{\text{su}} = 4186\ \text{J/kg}\cdot\text{K}$):

| İndis | Malzeme | Özgül Isı $c$ ($\text{J/kg}\cdot\text{K}$) | Özkütle $\rho$ ($\text{kg/m}^3$) | Boyca Uzama $\alpha$ ($1/\text{K}$) | Isı İletkenliği $k$ ($\text{W/m}\cdot\text{K}$) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | Alüminyum | 900 | 2700 | $23 \times 10^{-6}$ | 237 |
| 1 | Bakır | 385 | 8960 | $17 \times 10^{-6}$ | 401 |
| 2 | Demir | 450 | 7870 | $12 \times 10^{-6}$ | 80 |
| 3 | Gümüş | 235 | 10490 | $19 \times 10^{-6}$ | 429 |
| 4 | Altın | 129 | 19300 | $14 \times 10^{-6}$ | 318 |
| 5 | Kurşun | 128 | 11340 | $29 \times 10^{-6}$ | 35 |
| 6 | Titanyum | 523 | 4510 | $8.6 \times 10^{-6}$ | 22 |
| 7 | Cam | 840 | 2500 | $9 \times 10^{-6}$ | 1.0 |

---

## Teknik Kısıtlamalar ve Uygulanan Yapılar

* **Dil:** Standart C (grafik arayüz veya harici görsel kütüphane kullanılmamıştır).
* **Veri Yapısı:** `struct` kullanılmadan tüm malzeme verileri aynı indisli paralel dizilerde saklanmıştır.
* **Pointer Aritmetiği:** Dizi elemanlarına `[]` yerine yalnızca `*(dizi + i)` pointer aritmetiği ile erişilmiştir.
* **Dinamik Bellek Yönetimi:** Her deneyde 8 elemanlı sonuç dizisi `malloc` ile dinamik olarak ayrılmış, `NULL` kontrolü yapılmış ve işlem sonunda `free` ile serbest bırakılmıştır.
* **Girdi Doğrulama:**
  * Negatif olamayacak büyüklükler (kütle, uzunluk, alan, hacim, kalınlık, güç) `if` veya `fabs` yerine **ternary operatör (`?:`)** ile mutlak değere çevrilmiştir.
  * Sıfıra bölme hataları (`m=0`, `d=0`, `P=0`, `m1=m2=0`) ve geçersiz menü seçimleri kontrol altına alınmıştır.
* **Ortak Fonksiyon:** En yüksek ve en düşük sonuçlu malzemeler `enBuyukEnKucuk` fonksiyonu ile işaretli karşılaştırma yapılarak belirlenir.

---

## Derleme ve Çalıştırma

Projeyi derlemek ve çalıştırmak için terminalde şu komutları kullanabilirsiniz:

```bash
gcc avp_projesi.c -o simulasyon
./simulasyon
