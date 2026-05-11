#include <stdio.h>
#include <string.h>
#include "dataset.h"
#include "system.h"
#include "heap.h"
#include "queue.h"

typedef enum {
    BOLUM_YOK,
    BOLUM_KURYELER,
    BOLUM_TESLIMATLAR
} DatasetBolumu;

static void satirSonunuTemizle(char *satir) {
    size_t uzunluk = strlen(satir);

    while (uzunluk > 0 && (satir[uzunluk - 1] == '\n' || satir[uzunluk - 1] == '\r')) {
        satir[uzunluk - 1] = '\0';
        uzunluk--;
    }
}

void deneyselVeriSetiYukle(const char *dosyaAdi) {
    FILE *dosya = fopen(dosyaAdi, "r");
    char satir[512];
    DatasetBolumu bolum = BOLUM_YOK;
    int eklenenKurye = 0;
    int eklenenTeslimat = 0;
    int atlananKayit = 0;

    if (dosya == NULL) {
        printf("%s dosyasi acilamadi.\n", dosyaAdi);
        return;
    }

    while (fgets(satir, sizeof(satir), dosya) != NULL) {
        satirSonunuTemizle(satir);

        if (satir[0] == '\0') {
            continue;
        }

        if (strcmp(satir, "[KURYELER]") == 0) {
            bolum = BOLUM_KURYELER;
            continue;
        }

        if (strcmp(satir, "[TESLIMATLAR]") == 0) {
            bolum = BOLUM_TESLIMATLAR;
            continue;
        }

        if (bolum == BOLUM_KURYELER) {
            int id;
            char ad[MAX_AD];
            char bolge[MAX_AD];

            if (sscanf(satir, "%d;%49[^;];%49[^\n]", &id, ad, bolge) == 3 &&
                kuryeEkleParametreli(id, ad, bolge)) {
                eklenenKurye++;
            } else {
                atlananKayit++;
            }
        } else if (bolum == BOLUM_TESLIMATLAR) {
            int id;
            int aciliyet;
            int mesafe;
            int paketTuru;
            char musteriAdi[MAX_AD];
            char adres[MAX_ADRES];
            char bolge[MAX_AD];

            if (sscanf(satir,
                       "%d;%49[^;];%99[^;];%49[^;];%d;%d;%d",
                       &id,
                       musteriAdi,
                       adres,
                       bolge,
                       &aciliyet,
                       &mesafe,
                       &paketTuru) == 7 &&
                teslimatEkleParametreli(id,
                                        musteriAdi,
                                        adres,
                                        bolge,
                                        aciliyet,
                                        mesafe,
                                        paketTuru)) {
                eklenenTeslimat++;
            } else {
                atlananKayit++;
            }
        } else {
            atlananKayit++;
        }
    }

    fclose(dosya);

    printf("%d kurye eklendi.\n", eklenenKurye);
    printf("%d teslimat eklendi.\n", eklenenTeslimat);
    printf("%d tekrar eden veya hatali kayit atlandi.\n", atlananKayit);
    printf("Dataset Queue, Heap ve ana teslimat dizisine islendi.\n");
}

void deneyselVeriSetiDurumuGoster(void) {
    printf("\nDeneysel veri seti durumu:\n");
    printf("Toplam kurye sayisi: %d\n", toplamKuryeSayisi());
    printf("Toplam teslimat sayisi: %d\n", toplamTeslimatSayisi());
    printf("Bekleyen teslimat sayisi: %d\n", teslimatDurumSayisi(0));
    printf("Atanmis teslimat sayisi: %d\n", teslimatDurumSayisi(1));
    printf("Teslim edilmis teslimat sayisi: %d\n", teslimatDurumSayisi(2));
    printf("Heap icinde bekleyen teslimat var mi?: %s\n", heapBosMu() ? "Hayir" : "Evet");
    printf("Queue icinde kayit var mi?: %s\n", queueBosMu() ? "Hayir" : "Evet");
}
