#include <stdio.h>
#include <stdlib.h>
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

static float rastgele_deger(int min10, int max10)
{
    return (rand() % (max10 - min10 + 1) + min10) / 10.0f;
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

    if (batarya < 2) {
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