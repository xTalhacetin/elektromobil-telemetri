#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"

int main() {

   float batarya_sicakligi;
    int sarj;
    char kapi;
    int fren;
    int secim;

    srand(time(NULL));

    printf("------- ELEKTROMOBİL GÜVENLİK KONTROLÜ -------\n");
    printf("Batarya Sıcaklığı (°C): ");
    scanf("%f", &batarya_sicakligi);
    printf("Şarj Yüzdesi (%%): ");
    scanf("%d", &sarj);
    printf("Kapı Durumu (A/K): ");
    scanf(" %c", &kapi);
    printf("Fren Pedalı (1:Basılı, 0:Değil): ");
    scanf("%d", &fren);

    if (batarya_sicakligi < -100.0f || batarya_sicakligi > 200.0f) {
        printf("[SONUÇ] HATA: Batarya çok soğuk veya çok sıcak!\n");
        return 1;
    }
    if (batarya_sicakligi > 60.0f) {
        printf("[SONUÇ] KRİTİK HATA: Motor Aşırı Isındı! Sürüş Engellendi.\n");
        return 1;
    }
    if (sarj < 10) {
        printf("[SONUÇ] HATA: Şarj yetersiz!\n");
        return 1;
    }
    if (kapi == 'A' || kapi == 'a') {
        printf("[SONUÇ] HATA: Kapı açık!\n");
        return 1;
    }
    if (fren != 1) {
        printf("[SONUÇ] HATA: Fren pedalına basılmalı!\n");
        return 1;
    }

    printf("[SONUÇ] BAŞARILI: SİSTEM HAZIR. MOTOR BAŞLATILIYOR...\n");

    sistemi_kur(batarya_sicakligi, sarj);

    while (1) {
        printf("\n------- TUFAN ELEKTROMOBİL SÜRÜŞ SİMÜLASYONU -------\n");
        printf("1. Gaza Bas\n");
        printf("2. Frene Bas\n");
        printf("3. Rejeneratif Frenleme Yap\n");
        printf("4. Anlık Telemetri ve İstatistikleri Oku\n");
        printf("5. Sistemi Kapat\n");
        printf("Seçiminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("[HATA] Geçersiz giriş! Lütfen 1-5 arası bir sayı girin.\n");
            continue;
        }
        switch (secim) {
        case 1:
            gaza_bas();
            break;
        case 2:
            frene_bas();
            break;
        case 3:
            rejen_fren();
            break;
        case 4:
            telemetri_ve_istatistik_yazdir();
            break;
        case 5:
            sistemi_kapat();
            return 0;
        default:
            printf("[HATA] Geçersiz seçim! 1-5 arası bir sayı girin.\n");
        }
    }

    return 0;
}