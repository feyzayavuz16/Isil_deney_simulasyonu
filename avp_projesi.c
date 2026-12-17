#include<stdio.h>
#define C_SU 4186.0

void enYuksekEnDusukYazdir(const char **malzemeler, const double *sonuclar, const char *birim, int ondalik) {
    int maxIdx, minIdx;
    enBuyukEnKucuk(sonuclar, 8, &maxIdx, &minIdx);

    if (ondalik == 6) {
        printf("En yuksek:%s (%.6f %s)\n", *(malzemeler + maxIdx), *(sonuclar + maxIdx), birim);

        printf("En dusuk :%s (%.6f %s)\n", *(malzemeler + minIdx), *(sonuclar + minIdx), birim);
    } else {
        printf("En yuksek:%s (%.2f %s)\n", *(malzemeler + maxIdx), *(sonuclar + maxIdx), birim);
        printf("En dusuk :%s (%.2f %s)\n", *(malzemeler + minIdx), *(sonuclar + minIdx), birim);
    }
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {

    if (*(sonuclar + i) > *(sonuclar + *maxIndis)){
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}


void IsiMiktari(const char **malzemeler, const double *c){
double kutle;
double sicaklik_degisimi;

printf("Cismin kutlesini giriniz (kg): ");
scanf("%lf",&kutle);
 kutle= (kutle < 0) ? -kutle : kutle;

printf("Sicaklik degisimini giriniz (C): ");
scanf("%lf",&sicaklik_degisimi);

double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

printf("\nDeney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", kutle, sicaklik_degisimi);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = kutle * (*(c + i)) * sicaklik_degisimi;
        printf("%-10s: Q = %10.2f J", *(malzemeler + i), *(sonuclar + i));

        if (sicaklik_degisimi < 0)
            printf(" (cisim isi verdi)");
        else if (sicaklik_degisimi > 0)
         printf(" (cisim isi aldi)");
        printf("\n");
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "J", 2);
    free(sonuclar);
}


void SicaklikDegisimi(const char **malzemeler, const double *c){
double isi;
double m;

printf("Cisme verilen/alinan isiyi giriniz : ");
scanf("%lf",&isi);


do {
    printf("Cismin kutlesini giriniz (kg): ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;
    if (m == 0) printf("Uyari: Kutle sifir olamaz! Tekrar giriniz.\n");
    } while (m == 0);

 double *sonuclar = (double *)malloc(8* sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
printf("\nDeney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", isi, m);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = isi / (m * (*(c + i)));
        printf("%-10s: dT = %10.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "C", 2);
    free(sonuclar);

}

void KutleOlcumu(const char **malzemeler, const double *oz_kutle) {
    double hacim;
    printf("Numunenin hacmini giriniz (m^3): ");
    scanf("%lf", &hacim);
     hacim= (hacim<0) ? -hacim : hacim;

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 3 : Kutle Olcumu (V = %.4f m^3)\n", hacim);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i <8; i++) {
        *(sonuclar + i) = (*(oz_kutle + i)) * hacim;
        printf("%-10s: m = %10.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "kg", 2);
    free(sonuclar);
}

void IsiSigasi(const char **malzemeler, const double *oz_kutle, const double *c) {
    double hacim;

    printf("Numunenin hacmini giriniz (m^3): ");
    scanf("%lf", &hacim);
    hacim = (hacim<0)? -hacim : hacim;

    double *sonuclar = (double *)malloc(8* sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 4 : Isi Sigasi (V = %.4f m^3)\n", hacim);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        double kutle = (*(oz_kutle + i)) * hacim;
        *(sonuclar + i) = kutle * (*(c + i));
        printf("%-10s: C = %10.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "J/K", 2);
    free(sonuclar);
}

void BoycaUzama(const char **malzemeler, const double *alpha) {
    double L0, T;

    printf("\nCubugun ilk boyunu giriniz (m): \n");
    scanf("%lf", &L0);
    L0<

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &T);
    T= (T<0)? - T : T;

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 5 : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", L0, T);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        double dL_metre = L0 * (*(alpha + i)) * T;
        double dL_mm = dL_metre * 1000.0;
        double L_son = L0 + dL_metre;
        *(sonuclar + i) = dL_mm;

        printf("%-10s: dL = %8.2f mm | L_son = %.6f m\n", *(malzemeler + i), dL_mm, L_son);
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "mm", 2);
    free(sonuclar);
}

void HacimceGenlesme(const char **malzemeler, const double *alpha) {
    double V0, T;
    printf("Cismin ilk hacmini giriniz (m^3): ");
    scanf("%lf", &V0);
    V0 = (V0 < 0) ? -V0 : V0;

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &T);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 6 : Hacimce Genlesme (V0 = %.4f m^3, dT = %.2f C)\n", V0, T);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {

        *(sonuclar + i) = V0 * (3.0 * (*(alpha + i))) * T * 1000000.0;
        printf("%-10s: dV = %10.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "cm^3", 2);
    free(sonuclar);
}


void IsiIletimi(const char **malzemeler, const double *k) {
    double A, d, T1, T2;
    printf("Levhanin alanini giriniz (m^2): ");
    scanf("%lf", &A);
    A = (A < 0) ? -A : A;

    do {
        printf("Levhanin kalinligini giriniz (m): ");
        scanf("%lf", &d);
        d = (d < 0) ? -d : d;
        if (d == 0) printf("Uyari: Kalinlik sifir olamaz, Tekrar giriniz.\n");
    } while (d == 0);

    printf("Sicak tarafin sicakligini giriniz (C): ");
    scanf("%lf", &T1);
    printf("Soguk tarafin sicakligini giriniz (C): ");
    scanf("%lf", &T2);

    double *sonuclar = (double *)malloc(8* sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 7 : Isi Iletimi (A = %.2f m^2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n", A, d, T1, T2);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = ((*(k + i)) * A * (T1 - T2)) / d;
        printf("%-10s: P = %10.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "W", 2);
    free(sonuclar);
}
void IsiticiSuresi(const char **malzemeler, const double *c) {
    double m, T, P;
    printf("Cismin kutlesini giriniz (kg): ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    do {
        printf("Istenen sicaklik artisini giriniz (C): ");
        scanf("%lf", &T);
        if (T < 0) printf("Uyari: Isitici sogutma yapamaz, dT negatif olamaz, Tekrar giriniz.\n");
    } while (T < 0);

    do {
        printf("Isitici gucunu giriniz (W): ");
        scanf("%lf", &P);
        P = (P < 0) ? -P : P;
        if (P == 0) printf("Uyari: Guc sifir olamaz, Tekrar giriniz.\n");
    } while (P == 0);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, T, P);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {

        double saniye = (m * (*(c + i)) * T) / P;

        *(sonuclar + i) = saniye;

        int dakika = (int)(saniye / 60);
        double kalan_saniye = saniye - (dakika * 60);

        printf("%-10s: t = %8.2f s (%d dk : %05.2f sn)\n", *(malzemeler + i), saniye, dakika, kalan_saniye);
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "s", 2);
    free(sonuclar);
}

void IsilDenge(const char **malzemeler, const double *c) {
    double m1, T1, m2, T2;

    do {
        printf("Malzeme kutlesini giriniz m1 (kg): ");
        scanf("%lf", &m1);
        m1 = (m1 < 0) ? -m1 : m1;

        printf("Suyun kutlesini giriniz m2 (kg): ");
        scanf("%lf", &m2);
        m2 = (m2 < 0) ? -m2 : m2;

        if (m1 == 0 && m2 == 0) {
            printf("Uyari: m1 ve m2 ayni anda sifir olamaz Iki degeri tekrar giriniz.\n");
        }
    } while (m1 == 0 && m2 == 0);

    printf("Malzemenin ilk sicakligini giriniz T1 (C): ");
    scanf("%lf", &T1);
    printf("Suyun ilk sicakligini giriniz T2 (C): ");
    scanf("%lf", &T2);

    double *sonuclar = (double *)malloc(8* sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    printf("\nDeney 9 : Isil Denge (m1=%.2f kg, T1=%.2f C | m2=%.2f kg, T2=%.2f C)\n", m1, T1, m2, T2);
    if (T1 > T2) {
        printf("Durum: Malzeme isi verdi, su isi aldi.\n");
    } else if (T1 < T2) {
        printf("Durum: Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Durum: Isi alisverisi olmadi.\n");
    }
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = (m1 * (*(c + i)) * T1 + m2 * C_SU * T2) / (m1 * (*(c + i)) + m2 * C_SU);
        printf("%-10s: T_son = %8.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("----------------------------------------------------------\n");
    enYuksekEnDusukYazdir(malzemeler, sonuclar, "C", 2);
    free(sonuclar);
}

int main(){
    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus","Altin", "Kursun", "Titanyum", "Cam"};
    const double ozgul_isi[8] = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    const double ozkutle[8] = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    const double alpha[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    const double iletkenlik[8] = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    char muhendisAdi[100];
    char sicilNo[50];
    int secim = -1;
    int deneySayaci = 0;

    printf("=== MALZEME LABORATUVARI ISIL DENEY SIMULASYONU ===\n");
    printf("Muhendisin Adi Soyadi: ");
    fgets(muhendisAdi, sizeof(muhendisAdi), stdin);
    muhendisAdi[strcspn(muhendisAdi, "\n")] = 0;

    printf("Laboratuvar Sicil No : ");
    fgets(sicilNo, sizeof(sicilNo), stdin);
    sicilNo[strcspn(sicilNo, "\n")] = 0;

    while (1) {
        printf("\n================ DENEY MENUSU ================\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        if (secim == 0) {
            printf("\nOturum sonlandirildi. Toplam %d adet deney gerceklestirildi.\n", deneySayaci);
            break;
        }

        if (secim < 1 || secim > 9) {
            printf("Uyari: Gecersiz secim! Lutfen 0 ile 9 arasinda bir deger giriniz.\n");
            continue;
        }
        printf("\n============ DENEY TUTANAGI ============\n");
        switch (secim) {
            case 1:IsiMiktari(malzemeler, ozgul_isi); break;
            case 2:SicaklikDegisimi(malzemeler, ozgul_isi); break;
            case 3:KutleOlcumu(malzemeler, ozkutle); break;
            case 4:IsiSigasi(malzemeler, ozkutle, ozgul_isi); break;
            case 5:BoycaUzama(malzemeler, alpha); break;
            case 6:HacimceGenlesme(malzemeler, alpha); break;
            case 7:IsiIletimi(malzemeler, iletkenlik); break;
            case 8:IsiticiSuresi(malzemeler, ozgul_isi); break;
            case 9:IsilDenge(malzemeler, ozgul_isi); break;
        }
        deneySayaci++;
    }

return 0;

}


