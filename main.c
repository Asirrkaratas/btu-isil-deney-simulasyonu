/*
 * Bursa Teknik Üniversitesi - Bilgisayar Mühendisliği
 * Algoritmalar ve Programlama Proje Ödevi (2026-2027 Güz Dönemi)
 * Malzeme Laboratuvarı Isıl Deney Simülasyonu
 *
 * Öğrenci : Ahmed Aşir Karataş (26360859008 - Şube 1)
 *
 * Kurallar:
 *  - Yalnızca standart C dili, konsol tabanlı metin çıktısı
 *  - struct kullanılmaz; 8 malzeme paralel dizilerde tutulur
 *  - Dizi erişiminde yalnızca pointer aritmetiği (*(p + i)) kullanılır
 *  - Her deneyde malloc + NULL kontrolü + free kullanılır
 *  - Negatif olamayacak girdiler yalnızca ternary operatör (?:) ile mutlak değere çevrilir
 */

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MALZEME_SAYISI 8
#define C_SU 4186.0          /* Suyun özgül ısısı (J / kg·K) */
#define AD_BOYUT 100
#define SICIL_BOYUT 40

/* ======================== YARDIMCI FONKSİYONLAR ======================== */

/* Standart giriş tamponunda kalan fazla karakterleri temizler */
void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* boş döngü */
    }
}

/* Satır sonundaki '\n' veya '\r' karakterini pointer aritmetiği ile kaldırır */
void satirSonuTemizle(char *metin) {
    char *p = metin;
    while (*p != '\0') {
        if (*p == '\n' || *p == '\r') {
            *p = '\0';
            break;
        }
        p++;
    }
}

/* Kullanıcıdan boş olmayan bir metin (ad-soyad, sicil no) okur */
void metinOku(const char *mesaj, char *hedef, int boyut) {
    while (1) {
        printf("%s", mesaj);
        if (fgets(hedef, boyut, stdin) == NULL) {
            *hedef = '\0';
            continue;
        }
        satirSonuTemizle(hedef);
        if (*hedef != '\0') {
            break;
        }
        printf("  [Uyarı] Bu alan boş bırakılamaz, lütfen tekrar giriniz.\n");
    }
}

/* Kullanıcıdan geçerli bir tam sayı okur */
int tamSayiOku(const char *mesaj) {
    int deger;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%d", &deger) == 1) {
            tamponTemizle();
            return deger;
        }
        tamponTemizle();
        printf("  [Uyarı] Geçersiz giriş! Lütfen bir tam sayı giriniz.\n");
    }
}

/* Kullanıcıdan geçerli bir ondalıklı sayı okur */
double ondalikOku(const char *mesaj) {
    double deger;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%lf", &deger) == 1) {
            tamponTemizle();
            return deger;
        }
        tamponTemizle();
        printf("  [Uyarı] Geçersiz giriş! Lütfen sayısal bir değer giriniz.\n");
    }
}

/*
 * Negatif olamayacak büyüklükleri YALNIZCA ternary operatör (?:) ile
 * mutlak değere çevirir. (if ve abs/fabs kullanımı yasaktır.)
 */
double mutlakDegerTernary(double deger, const char *buyuklukAdi) {
    double sonuc = (deger < 0.0) ? -deger : deger;
    (deger < 0.0)
        ? printf("  [Uyarı] %s negatif olamaz! Mutlak değeri (%.4g) olarak alındı.\n",
                 buyuklukAdi, sonuc)
        : 0;
    return sonuc;
}

/* -0.00 görünümünü önlemek için sıfırı normalleştirir */
double sifirDuzelt(double x) {
    return (x == 0.0) ? 0.0 : x;
}

/*
 * UTF-8 Türkçe karakterleri doğru sayarak metni verilen genişliğe sola hizalar.
 * Yalnızca pointer aritmetiği kullanır.
 */
void hizaliYazdir(const char *metin, int genislik) {
    int gorunenKarakter = 0;
    const unsigned char *p = (const unsigned char *)metin;

    while (*p != '\0') {
        /* UTF-8 devam baytları (10xxxxxx) görünen karakter sayısını artırmaz */
        if ((*p & 0xC0) != 0x80) {
            gorunenKarakter++;
        }
        p++;
    }

    printf("%s", metin);
    while (gorunenKarakter < genislik) {
        putchar(' ');
        gorunenKarakter++;
    }
}

/*
 * Ortak en büyük ve en küçük sonuç bulma fonksiyonu.
 * İşaretli karşılaştırma yapar; eşitlikte indisi küçük olan malzeme korunur.
 */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* Tüm deneylerin üst kısmındaki ortak tutanak başlığını yazdırır */
void tutanakBaslikYazdir(const char *muhendisAdi, const char *sicilNo,
                         int deneyNo, const char *deneyAdi) {
    printf("\n==================== DENEY TUTANAĞI ====================\n");
    printf("Mühendis : %s\n", muhendisAdi);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney %d  : %s\n", deneyNo, deneyAdi);
}

/* En yüksek ve en düşük sonucu veren malzemeleri tutanak altına yazdırır */
void enYuksekEnDusukYazdir(const char * const *malzemeler,
                           const double *sonuclar, int n, const char *birim) {
    int maxIndis = 0;
    int minIndis = 0;

    enBuyukEnKucuk(sonuclar, n, &maxIndis, &minIndis);

    printf("--------------------------------------------------------\n");
    printf("En yüksek : %s (%.2f %s)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En düşük  : %s (%.2f %s)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
    printf("========================================================\n");
}

/* Deney seçim menüsünü ekrana basar */
void menuYazdir(void) {
    printf("\n================= ISIL DENEY MENÜSÜ =================\n");
    printf(" 1. Isı Miktarı Deneyi             (Q = m * c * ΔT)\n");
    printf(" 2. Sıcaklık Değişimi Deneyi       (ΔT = Q / (m * c))\n");
    printf(" 3. Kütle Ölçüm Deneyi             (m = ρ * V)\n");
    printf(" 4. Isı Sığası Deneyi              (C = ρ * V * c)\n");
    printf(" 5. Boyca Uzama Deneyi             (ΔL = L0 * α * ΔT)\n");
    printf(" 6. Hacimce Genleşme Deneyi        (ΔV = V0 * 3α * ΔT)\n");
    printf(" 7. Isı İletimi Deneyi             (P = k * A * (T1-T2) / d)\n");
    printf(" 8. Isıtıcı Süresi Deneyi          (t = m * c * ΔT / P)\n");
    printf(" 9. Isıl Denge (Kalorimetre) Deneyi\n");
    printf(" 0. Programdan Çıkış ve Oturum Özeti\n");
    printf("=====================================================\n");
}

/* ======================== DENEY FONKSİYONLARI ======================== */

/* Deney 1: Isı Miktarı Deneyi -> Q = m * c * ΔT */
void deneyIsiMiktari(const char *muhendisAdi, const char *sicilNo,
                     const char * const *malzemeler, const double *c,
                     const double *m, const double *dT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = sifirDuzelt((*m) * (*(c + i)) * (*dT));
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 1, "Isı Miktarı Deneyi");
    printf("Girdiler : m = %.2f kg, ΔT = %.2f °C\n", *m, *dT);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : Q = %12.2f J\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "J");

    if (*m == 0.0 || *dT == 0.0) {
        printf("Yorum    : Kütle veya sıcaklık değişimi sıfır olduğundan ısı alışverişi olmadı.\n");
    } else if (*dT < 0.0) {
        printf("Yorum    : ΔT negatif olduğundan sonuçlar negatiftir; cisim ısı verdi.\n");
        printf("           Özgül ısısı en yüksek olan Alüminyum en fazla ısı vermiştir.\n");
    } else {
        printf("Yorum    : ΔT pozitif olduğundan cisim ısı aldı.\n");
        printf("           Özgül ısısı en yüksek olan Alüminyum en fazla ısı gerektirir.\n");
    }

    free(sonuclar);
}

/* Deney 2: Sıcaklık Değişimi Deneyi -> ΔT = Q / (m * c) */
void deneySicaklikDegisimi(const char *muhendisAdi, const char *sicilNo,
                           const char * const *malzemeler, const double *c,
                           const double *Q, const double *m) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = sifirDuzelt((*Q) / ((*m) * (*(c + i))));
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 2, "Sıcaklık Değişimi Deneyi");
    printf("Girdiler : Q = %.2f J, m = %.2f kg\n", *Q, *m);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : ΔT = %10.2f °C\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "°C");

    if (*Q > 0.0) {
        printf("Yorum    : Cisimlere ısı verildi; özgül ısısı en düşük olan Kurşun en çok\n");
        printf("           ısınırken, özgül ısısı en yüksek Alüminyum en az ısınmıştır.\n");
    } else if (*Q < 0.0) {
        printf("Yorum    : Cisimlerden ısı alındı (soğuma); özgül ısısı en düşük olan Kurşun\n");
        printf("           sıcaklığını en fazla düşürmüştür.\n");
    } else {
        printf("Yorum    : Isı aktarımı sıfır olduğundan sıcaklık değişimi olmadı.\n");
    }

    free(sonuclar);
}

/* Deney 3: Kütle Ölçüm Deneyi -> m = ρ * V */
void deneyKutleOlcumu(const char *muhendisAdi, const char *sicilNo,
                      const char * const *malzemeler, const double *rho,
                      const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = sifirDuzelt((*(rho + i)) * (*V));
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 3, "Kütle Ölçüm Deneyi");
    printf("Girdiler : V = %.4f m³\n", *V);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : m = %12.2f kg\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "kg");
    printf("Yorum    : Aynı hacimde özkütlesi en büyük malzeme (Altın) en ağır,\n");
    printf("           özkütlesi en küçük malzeme (Cam) en hafiftir.\n");

    free(sonuclar);
}

/* Deney 4: Isı Sığası Deneyi -> önce m = ρ * V, sonra C = m * c */
void deneyIsiSigasi(const char *muhendisAdi, const char *sicilNo,
                    const char * const *malzemeler, const double *rho,
                    const double *c, const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * (*V);
        *(sonuclar + i) = sifirDuzelt(kutle * (*(c + i)));
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 4, "Isı Sığası Deneyi");
    printf("Girdiler : V = %.4f m³\n", *V);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : C = %12.2f J/K\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "J/K");
    printf("Yorum    : Isı sığası, cismin sıcaklığını 1 K artırmak için gereken ısıdır.\n");
    printf("           Sabit hacimde (ρ * c) çarpımı en büyük olan Demir en zor ısınır.\n");

    free(sonuclar);
}

/* Deney 5: Boyca Uzama Deneyi -> ΔL = L0 * α * ΔT (mm), L = L0 + ΔL (m, 6 basamak) */
void deneyBoycaUzama(const char *muhendisAdi, const char *sicilNo,
                     const char * const *malzemeler, const double *alpha,
                     const double *L0, const double *dT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double dL_metre = (*L0) * (*(alpha + i)) * (*dT);
        *(sonuclar + i) = sifirDuzelt(dL_metre * 1000.0); /* Diziye ΔL (mm) yazılır */
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 5, "Boyca Uzama Deneyi");
    printf("Girdiler : L0 = %.2f m, ΔT = %.2f °C\n", *L0, *dT);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double dL_mm = *(sonuclar + i);
        double L_son = (*L0) + (dL_mm / 1000.0);
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : ΔL = %8.2f mm | L = %.6f m\n", dL_mm, L_son);
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "mm");

    if (*dT > 0.0) {
        printf("Yorum    : Sıcaklık arttığı için çubuklar boyca uzadı (genleşme).\n");
        printf("           Uzama katsayısı en yüksek olan Kurşun en çok, Titanyum en az uzadı.\n");
    } else if (*dT < 0.0) {
        printf("Yorum    : Sıcaklık düştüğü için çubuklar boyca kısaldı (büzülme).\n");
    } else {
        printf("Yorum    : Sıcaklık değişimi sıfır olduğundan boy değişmedi.\n");
    }

    free(sonuclar);
}

/* Deney 6: Hacimce Genleşme Deneyi -> ΔV = V0 * (3α) * ΔT (cm³) */
void deneyHacimceGenlesme(const char *muhendisAdi, const char *sicilNo,
                          const char * const *malzemeler, const double *alpha,
                          const double *V0, const double *dT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double dV_m3 = (*V0) * (3.0 * (*(alpha + i))) * (*dT);
        *(sonuclar + i) = sifirDuzelt(dV_m3 * 1000000.0); /* 1 m³ = 10^6 cm³ */
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 6, "Hacimce Genleşme Deneyi");
    printf("Girdiler : V0 = %.4f m³, ΔT = %.2f °C\n", *V0, *dT);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : ΔV = %10.2f cm³\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "cm³");

    if (*dT > 0.0) {
        printf("Yorum    : İzotrop katılarda hacimce genleşme katsayısı yaklaşık 3α alınır.\n");
        printf("           Sıcaklık artışıyla en çok Kurşun, en az Titanyum genleşmiştir.\n");
    } else if (*dT < 0.0) {
        printf("Yorum    : Sıcaklık düşüşü nedeniyle tüm numunelerde hacimce büzülme oldu.\n");
    } else {
        printf("Yorum    : Sıcaklık değişimi sıfır olduğundan hacim değişmedi.\n");
    }

    free(sonuclar);
}

/* Deney 7: Isı İletimi Deneyi -> P = k * A * (T1 - T2) / d */
void deneyIsiIletimi(const char *muhendisAdi, const char *sicilNo,
                     const char * const *malzemeler, const double *k,
                     const double *A, const double *d,
                     const double *T1, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = sifirDuzelt(((*(k + i)) * (*A) * ((*T1) - (*T2))) / (*d));
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 7, "Isı İletimi Deneyi (Fourier)");
    printf("Girdiler : A = %.2f m², d = %.4f m, T1 = %.2f °C, T2 = %.2f °C\n",
           *A, *d, *T1, *T2);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : P = %12.2f W\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "W");

    if (*T1 > *T2) {
        printf("Yorum    : Isı T1 tarafından T2 tarafına akmaktadır.\n");
        printf("           Gümüş en yüksek ısı iletimini sağlarken Cam en iyi yalıtkandır.\n");
    } else if (*T1 < *T2) {
        printf("Yorum    : T2 > T1 olduğundan ısı akışı ters yönde (T2 -> T1) gerçekleşir.\n");
    } else {
        printf("Yorum    : İki yüzey aynı sıcaklıkta olduğundan ısı iletimi gerçekleşmez.\n");
    }

    free(sonuclar);
}

/* Deney 8: Isıtıcı Süresi Deneyi -> t = (m * c * ΔT) / P */
void deneyIsiticiSuresi(const char *muhendisAdi, const char *sicilNo,
                        const char * const *malzemeler, const double *c,
                        const double *m, const double *dT, const double *P) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = sifirDuzelt(((*m) * (*(c + i)) * (*dT)) / (*P));
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 8, "Isıtıcı Süresi Deneyi");
    printf("Girdiler : m = %.2f kg, ΔT = %.2f °C, P = %.2f W\n", *m, *dT, *P);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double saniye = *(sonuclar + i);
        long yuzdeSaniye = (long)(saniye * 100.0 + 0.5);
        long dakika = yuzdeSaniye / 6000;
        double kalanSaniye = (yuzdeSaniye % 6000) / 100.0;

        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : t = %10.2f s  (%ld dk : %05.2f sn)\n",
               saniye, dakika, kalanSaniye);
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "s");
    printf("Yorum    : Kayıpsız ısıtıcıda özgül ısısı en yüksek olan Alüminyum en uzun,\n");
    printf("           özgül ısısı en düşük olan Kurşun en kısa sürede hedef sıcaklığa ulaşır.\n");

    free(sonuclar);
}

/* Deney 9: Isıl Denge (Kalorimetre) Deneyi */
void deneyIsilDenge(const char *muhendisAdi, const char *sicilNo,
                    const char * const *malzemeler, const double *c,
                    const double *m1, const double *T1,
                    const double *m2, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("  [Hata] Sonuç dizisi için bellek ayrılamadı!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double pay = ((*m1) * (*(c + i)) * (*T1)) + ((*m2) * C_SU * (*T2));
        double payda = ((*m1) * (*(c + i))) + ((*m2) * C_SU);
        *(sonuclar + i) = sifirDuzelt(pay / payda);
    }

    tutanakBaslikYazdir(muhendisAdi, sicilNo, 9, "Isıl Denge (Kalorimetre) Deneyi");
    printf("Girdiler : m1 = %.2f kg, T1 = %.2f °C | m2(su) = %.2f kg, T2 = %.2f °C\n",
           *m1, *T1, *m2, *T2);
    printf("--------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        hizaliYazdir(*(malzemeler + i), 10);
        printf(" : T_son = %8.2f °C\n", *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, MALZEME_SAYISI, "°C");

    if (*T1 > *T2) {
        printf("Yorum    : T1 > T2 olduğundan malzeme ısı verdi, su ısı aldı.\n");
        printf("           Suyun özgül ısısı (4186 J/kg·K) yüksek olduğundan denge suya yakın kalır.\n");
    } else if (*T1 < *T2) {
        printf("Yorum    : T1 < T2 olduğundan su ısı verdi, malzeme ısı aldı.\n");
        printf("           Özgül ısısı yüksek malzeme sudan daha çok ısı çekerek dengeyi daha fazla düşürür.\n");
    } else {
        printf("Yorum    : T1 = T2 olduğundan ısı alışverişi olmadı.\n");
    }

    free(sonuclar);
}

/* ======================== ANA PROGRAM ======================== */

int main(void) {
    /* Bölüm 2.0: 8 malzeme paralel dizileri (struct kullanılmadan) */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    const double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAdi[AD_BOYUT];
    char sicilNo[SICIL_BOYUT];
    int secim = -1;
    int yapilanDeneySayisi = 0;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    printf("========================================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SİMÜLASYONU (SI)\n");
    printf("========================================================\n");

    metinOku("Mühendisin Adı Soyadı      : ", muhendisAdi, AD_BOYUT);
    metinOku("Laboratuvar Sicil Numarası : ", sicilNo, SICIL_BOYUT);

    printf("\nHoş geldiniz, %s (Sicil No: %s).\n", muhendisAdi, sicilNo);

    do {
        menuYazdir();

        /* 0-9 aralığında geçerli bir menü seçimi alınır */
        while (1) {
            secim = tamSayiOku("Seçiminiz (0-9): ");
            if (secim >= 0 && secim <= 9) {
                break;
            }
            printf("  [Uyarı] Geçersiz seçim (%d)! Lütfen 0 ile 9 arasında bir değer giriniz.\n",
                   secim);
        }

        switch (secim) {
            case 1: {
                double m = mutlakDegerTernary(ondalikOku("Cismin kütlesi m (kg)           : "), "Kütle");
                double dT = ondalikOku("Sıcaklık değişimi ΔT (°C)       : ");
                deneyIsiMiktari(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &m, &dT);
                yapilanDeneySayisi++;
                break;
            }
            case 2: {
                double Q = ondalikOku("Cisme verilen ısı Q (J)         : ");
                double m;
                do {
                    m = mutlakDegerTernary(ondalikOku("Cismin kütlesi m (kg)           : "), "Kütle");
                    if (m == 0.0) {
                        printf("  [Uyarı] Kütle sıfır olamaz (sıfıra bölme hatası)! Yeniden giriniz.\n");
                    }
                } while (m == 0.0);
                deneySicaklikDegisimi(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &Q, &m);
                yapilanDeneySayisi++;
                break;
            }
            case 3: {
                double V = mutlakDegerTernary(ondalikOku("Numunenin hacmi V (m³)          : "), "Hacim");
                deneyKutleOlcumu(muhendisAdi, sicilNo, malzemeler, ozkutle, &V);
                yapilanDeneySayisi++;
                break;
            }
            case 4: {
                double V = mutlakDegerTernary(ondalikOku("Numunenin hacmi V (m³)          : "), "Hacim");
                deneyIsiSigasi(muhendisAdi, sicilNo, malzemeler, ozkutle, ozgulIsi, &V);
                yapilanDeneySayisi++;
                break;
            }
            case 5: {
                double L0 = mutlakDegerTernary(ondalikOku("Çubuğun ilk boyu L0 (m)         : "), "İlk boy");
                double dT = ondalikOku("Sıcaklık değişimi ΔT (°C)       : ");
                deneyBoycaUzama(muhendisAdi, sicilNo, malzemeler, uzamaKatsayisi, &L0, &dT);
                yapilanDeneySayisi++;
                break;
            }
            case 6: {
                double V0 = mutlakDegerTernary(ondalikOku("Cismin ilk hacmi V0 (m³)        : "), "İlk hacim");
                double dT = ondalikOku("Sıcaklık değişimi ΔT (°C)       : ");
                deneyHacimceGenlesme(muhendisAdi, sicilNo, malzemeler, uzamaKatsayisi, &V0, &dT);
                yapilanDeneySayisi++;
                break;
            }
            case 7: {
                double A = mutlakDegerTernary(ondalikOku("Levhanın alanı A (m²)           : "), "Alan");
                double d;
                do {
                    d = mutlakDegerTernary(ondalikOku("Levhanın kalınlığı d (m)        : "), "Kalınlık");
                    if (d == 0.0) {
                        printf("  [Uyarı] Kalınlık sıfır olamaz (sıfıra bölme hatası)! Yeniden giriniz.\n");
                    }
                } while (d == 0.0);
                double T1 = ondalikOku("Sıcak tarafın sıcaklığı T1 (°C) : ");
                double T2 = ondalikOku("Soğuk tarafın sıcaklığı T2 (°C) : ");
                deneyIsiIletimi(muhendisAdi, sicilNo, malzemeler, isiIletkenligi,
                                &A, &d, &T1, &T2);
                yapilanDeneySayisi++;
                break;
            }
            case 8: {
                double m = mutlakDegerTernary(ondalikOku("Cismin kütlesi m (kg)           : "), "Kütle");
                double dT;
                do {
                    dT = ondalikOku("İstenen sıcaklık artışı ΔT (°C) : ");
                    if (dT < 0.0) {
                        printf("  [Uyarı] Isıtıcı soğutma yapamaz; ΔT negatif olamaz! Yeniden giriniz.\n");
                    }
                } while (dT < 0.0);
                double P;
                do {
                    P = mutlakDegerTernary(ondalikOku("Isıtıcının gücü P (W)           : "), "Güç");
                    if (P == 0.0) {
                        printf("  [Uyarı] Isıtıcı gücü sıfır olamaz (sıfıra bölme hatası)! Yeniden giriniz.\n");
                    }
                } while (P == 0.0);
                deneyIsiticiSuresi(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &m, &dT, &P);
                yapilanDeneySayisi++;
                break;
            }
            case 9: {
                double m1, m2, T1, T2;
                do {
                    m1 = mutlakDegerTernary(ondalikOku("Malzemenin kütlesi m1 (kg)      : "), "Malzeme kütlesi");
                    m2 = mutlakDegerTernary(ondalikOku("Suyun kütlesi m2 (kg)           : "), "Su kütlesi");
                    if (m1 == 0.0 && m2 == 0.0) {
                        printf("  [Uyarı] m1 ve m2 birlikte sıfır olamaz (payda sıfır)! İkisini yeniden giriniz.\n");
                    }
                } while (m1 == 0.0 && m2 == 0.0);
                T1 = ondalikOku("Malzemenin ilk sıcaklığı T1 (°C): ");
                T2 = ondalikOku("Suyun ilk sıcaklığı T2 (°C)     : ");
                deneyIsilDenge(muhendisAdi, sicilNo, malzemeler, ozgulIsi,
                               &m1, &T1, &m2, &T2);
                yapilanDeneySayisi++;
                break;
            }
            case 0:
                printf("\n==================== OTURUM ÖZETİ ====================\n");
                printf("Mühendis             : %s\n", muhendisAdi);
                printf("Sicil No             : %s\n", sicilNo);
                printf("Yapılan deney sayısı : %d\n", yapilanDeneySayisi);
                printf("Laboratuvar simülasyonu kapatılıyor. İyi çalışmalar!\n");
                printf("======================================================\n");
                break;
        }
    } while (secim != 0);

    return 0;
}
