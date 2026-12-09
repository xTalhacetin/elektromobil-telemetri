#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"

static float hiz = 0.0f;
static int batarya = 0;
static float motor_sicakligi = 0.0f;
static float batarya_sicakligi = 0.0f;

static float hizlanma_kayitlari[MAX_KAYIT];
static float yavaslama_kayitlari[MAX_KAYIT];
static float rejen_kayitlari[MAX_KAYIT];

static int hizlanma_sayac = 0;
static int yavaslama_sayac = 0;
static int rejen_sayac = 0;

static float rastgele_deger(int min, int max)
{
    return (rand() % (max - min + 1) + min) / 10.0f;
}

static void sogumayi_sinirla()
{
    if (motor_sicakligi < ORTAM_SICAKLIGI)
        motor_sicakligi = ORTAM_SICAKLIGI;
    if (batarya_sicakligi < ORTAM_SICAKLIGI)
        batarya_sicakligi = ORTAM_SICAKLIGI;
}

static void isinmayi_kontrol_et()
{
    if (motor_sicakligi > MOTOR_KRITIK || batarya_sicakligi > BATARYA_KRITIK) {
        printf("KRİTİK HATA: Aşırı Isınma! Sistem acil kapatılıyor.\n");
        exit(1);
    }
}

void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj)
{
    hiz = 0.0f;
    batarya = baslangic_sarj;
    motor_sicakligi = baslangic_sicaklik;
    batarya_sicakligi = baslangic_sicaklik;
}

void gaza_bas()
{
    float artis;

    if (batarya <= 1) {
        batarya = 0;
        printf("[UYARI] Batarya Tükendi! Araç hareket ettirilemiyor.\n");
        return;
    }

    artis = rastgele_deger(20, 100);
    hiz = hiz + artis;
    if (hiz > MAX_HIZ)
        hiz = MAX_HIZ;

    if (hizlanma_sayac < MAX_KAYIT) {
        hizlanma_kayitlari[hizlanma_sayac] = artis;
        hizlanma_sayac++;
    }

    batarya = batarya - 2;
    motor_sicakligi = motor_sicakligi + 5.0f;
    batarya_sicakligi = batarya_sicakligi + 2.0f;

    printf("[BİLGİ] Gaza basıldı. Araç %.1f km/s hızlandı. Motor: %.1f°C, Batarya: %.1f°C\n",
           artis, motor_sicakligi, batarya_sicakligi);

    isinmayi_kontrol_et();
}

void frene_bas()
{
    float dusus;

    if (hiz <= 0.0f) {
        printf("[UYARI] Araç zaten duruyor!\n");
        return;
    }

    dusus = rastgele_deger(50, 150);
    hiz = hiz - dusus;
    if (hiz < 0.0f)
        hiz = 0.0f;

    if (yavaslama_sayac < MAX_KAYIT) {
        yavaslama_kayitlari[yavaslama_sayac] = dusus;
        yavaslama_sayac++;
    }

    motor_sicakligi = motor_sicakligi - 3.0f;
    batarya_sicakligi = batarya_sicakligi - 1.0f;
    sogumayi_sinirla();

    printf("[BİLGİ] Frene basıldı. Araç %.1f km/s yavaşladı. Motor: %.1f°C, Batarya: %.1f°C\n",
           dusus, motor_sicakligi, batarya_sicakligi);
}

void rejen_fren()
{
    float dusus;

    if (hiz <= 0.0f) {
        printf("[UYARI] Araç zaten duruyor!\n");
        return;
    }

    dusus = rastgele_deger(20, 100);
    hiz = hiz - dusus;
    if (hiz < 0.0f)
        hiz = 0.0f;

    if (rejen_sayac < MAX_KAYIT) {
        rejen_kayitlari[rejen_sayac] = dusus;
        rejen_sayac++;
    }

    batarya = batarya + 1;
    if (batarya > 100)
        batarya = 100;

    motor_sicakligi = motor_sicakligi - 2.0f;
    batarya_sicakligi = batarya_sicakligi + 1.0f;
    sogumayi_sinirla();

    printf("[BİLGİ] Rejeneratif fren devrede. Araç %.1f km/s yavaşladı. Batarya şarj oluyor.\n",
           dusus);

    isinmayi_kontrol_et();
}

static float hizlanma_ortalamasi()
{
    int i;
    float toplam = 0.0f;
    if (hizlanma_sayac == 0)
        return 0.0f;
    for (i = 0; i < hizlanma_sayac; i++)
        toplam = toplam + hizlanma_kayitlari[i];
    return toplam / hizlanma_sayac;
}

static float yavaslama_ortalamasi()
{
    int i;
    float toplam = 0.0f;
    if (yavaslama_sayac == 0)
        return 0.0f;
    for (i = 0; i < yavaslama_sayac; i++)
        toplam = toplam + yavaslama_kayitlari[i];
    return toplam / yavaslama_sayac;
}

static float rejen_ortalamasi()
{
    int i;
    float toplam = 0.0f;
    if (rejen_sayac == 0)
        return 0.0f;
    for (i = 0; i < rejen_sayac; i++)
        toplam = toplam + rejen_kayitlari[i];
    return toplam / rejen_sayac;
}

static void istatistikleri_yazdir()
{
    printf("------- SÜRÜŞ İSTATİSTİKLERİ -------\n");
    printf("Gaza Basma Sayısı: %d (Ortalama Artış: %.2f km/s)\n",
           hizlanma_sayac, hizlanma_ortalamasi());
    printf("Frene Basma Sayısı: %d (Ortalama Düşüş: %.2f km/s)\n",
           yavaslama_sayac, yavaslama_ortalamasi());
    printf("Rejeneratif Frenleme Sayısı: %d (Ortalama Düşüş: %.2f km/s)\n",
           rejen_sayac, rejen_ortalamasi());
    printf("------------------------------------\n");
}

void telemetri_ve_istatistik_yazdir()
{
    printf("--------- ANLIK TELEMETRİ ----------\n");
    printf("Güncel Hız: %.1f km/s\n", hiz);
    printf("Batarya: %%%d\n", batarya);
    printf("Motor Sıcaklığı: %.1f °C\n", motor_sicakligi);
    printf("Batarya Sıcaklığı: %.1f °C\n", batarya_sicakligi);
    printf("------------------------------------\n");
    istatistikleri_yazdir();
}

void sistemi_kapat()
{
    printf("[BİLGİ] Sistem kapatılıyor... Son Sürüş İstatistikleri:\n");
    istatistikleri_yazdir();
    printf("[BİLGİ] Motor güvenli bir şekilde kapatıldı. İyi günler!\n");
}