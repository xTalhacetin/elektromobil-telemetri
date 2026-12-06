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