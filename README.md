# Malzeme Laboratuvarı Isıl Deney Simülasyonu (C)

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama (2026–2027 Güz Dönemi)** dersi proje ödevi kapsamında saf C diliyle geliştirilmiş, konsol tabanlı ısıl deney simülasyonudur.

## Proje Özeti

Program, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme (**Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam**) üzerinde dokuz farklı ısıl deneyi SI birimleriyle yürütmesini simüle eder. Her deneyin çıktısı mühendis adı ve laboratuvar sicil numarasıyla birlikte düzenli hizalanmış bir **Deney Tutanağı** biçiminde sunulur; en yüksek ve en düşük sonucu veren malzemeler ile fiziksel yorum ekrana yazdırılır.

## Desteklenen Deneyler

| No | Deney Adı | Formül | Çıktı Birimi |
| :-: | :--- | :--- | :---: |
| 1 | Isı Miktarı Deneyi | $Q = m \cdot c \cdot \Delta T$ | `J` |
| 2 | Sıcaklık Değişimi Deneyi | $\Delta T = \frac{Q}{m \cdot c}$ | `°C` |
| 3 | Kütle Ölçüm Deneyi | $m = \rho \cdot V$ | `kg` |
| 4 | Isı Sığası Deneyi | $C = \rho \cdot V \cdot c$ | `J/K` |
| 5 | Boyca Uzama Deneyi | $\Delta L = L_0 \cdot \alpha \cdot \Delta T,\quad L = L_0 + \Delta L$ | `mm` ve `m` |
| 6 | Hacimce Genleşme Deneyi | $\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$ | `cm³` |
| 7 | Isı İletimi Deneyi (Fourier) | $P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$ | `W` |
| 8 | Isıtıcı Süresi Deneyi | $t = \frac{m \cdot c \cdot \Delta T}{P}$ | `s` (`dk : sn`) |
| 9 | Isıl Denge (Kalorimetre) Deneyi | $T_{\text{son}} = \frac{m_1 c T_1 + m_2 c_{\text{su}} T_2}{m_1 c + m_2 c_{\text{su}}}$ | `°C` |

## Teknik Özellikler ve Uygulanan Kurallar

- **Saf C / Konsol Tabanlı:** Grafik veya görsel kütüphane kullanılmaz; yalnızca standart C (`stdio.h`, `stdlib.h`) ile yazılmıştır (Windows konsolunda UTF-8 Türkçe karakterler için koşullu `#ifdef _WIN32` ile `SetConsoleOutputCP(65001)` kullanılır).
- **Paralel Diziler (`struct` yok):** Sekiz malzemenin adı ve dört fiziksel özelliği aynı indisli paralel dizilerde saklanır; suyun özgül ısısı `#define C_SU 4186.0` olarak tanımlanır.
- **Pointer Aritmetiği:** Dizi elemanlarına erişim kod boyunca yalnızca pointer aritmetiği (`*(p + i)`) ile yapılır; köşeli parantezli erişim (`dizi[i]`) kullanılmaz.
- **Dinamik Bellek Yönetimi:** Her deneyde sonuç dizisi `malloc` ile dinamik olarak ayrılır, `NULL` kontrolü yapılır ve yazdırma sonrasında `free` ile serbest bırakılır.
- **Girdi Doğrulama:**
  - Negatif olamayacak büyüklükler (kütle, uzunluk, alan, hacim, kalınlık, güç) yalnızca **ternary operatör (`?:`)** ile mutlak değere çevrilir (`if` ve `abs`/`fabs` kullanılmaz).
  - Sıfıra bölme durumları (Deney 2 `m = 0`, Deney 7 `d = 0`, Deney 8 `P = 0` ve `ΔT < 0`, Deney 9 `m1 = m2 = 0`) ile menü dışı seçimler yakalanır ve kullanıcıdan değer yeniden istenir.
- **Ortak Karşılaştırma Fonksiyonu:** En yüksek ve en düşük sonuçlar işaretli karşılaştırma yapan ve eşitlikte küçük indisi koruyan tek bir `enBuyukEnKucuk` fonksiyonuyla bulunur.

## Derleme ve Çalıştırma

### GCC (Terminal / Komut Satırı)
```bash
gcc -Wall -Wextra -std=c11 main.c -o simulasyon
./simulasyon      # Linux / macOS
simulasyon.exe    # Windows
```

### Code::Blocks
1. `File -> New -> Project -> Console application -> C` yolunu izleyin.
2. Oluşan `main.c` dosyasının içeriğini bu depodaki `main.c` ile değiştirin.
3. **Build and Run (`F9`)** ile derleyip çalıştırın.

## Dosya Yapısı

```text
.
├── main.c        # Simülasyonun tüm kaynak kodu
└── README.md     # Proje tanıtım ve kullanım kılavuzu
```

## Geliştirici

- **Ad Soyad:** Ahmed Aşir Karataş
- **Öğrenci Numarası:** 26360859008
- **Şube:** Şube 1
- **Bölüm:** Bursa Teknik Üniversitesi – Bilgisayar Mühendisliği
