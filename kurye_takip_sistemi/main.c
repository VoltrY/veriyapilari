#include <stdio.h>
#include <string.h>
#include "system.h"
#include "graph.h"
#include "performance.h"
#include "dataset.h"

void deneyselMenu(void) {
    int secim;

    do {
        /* Bu menu veri yapısı karşılaştırmalarını göstermek icindir. */
        printf("\n===== DENEYSEL VERI YAPISI İŞLEMLERİ =====\n");
        printf("1. Queue mantigina gore siradaki teslimatı göster\n");
        printf("2. Heap mantigina gore en oncelikli teslimatı göster\n");
        printf("3. Array ile en oncelikli teslimatı lineer arama ile bul\n");
        printf("4. Bolge grafigini göster\n");
        printf("5. BFS calistir\n");
        printf("6. DFS calistir\n");
        printf("7. Performans testi calistir\n");
        printf("8. Deneysel veri seti yukle\n");
        printf("9. Deneysel veri seti durumunu göster\n");
        printf("0. Ana menuye don\n");
        printf("Seçiminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Gecersiz giris.\n");
            return;
        }

        switch (secim) {
            case 1:
                /* Queue sadece FIFO mantigini göstermek icin kullanılır. */
                queueSiradakiTeslimatiGoster();
                break;
            case 2:
                heapOncelikliTeslimatiGoster();
                break;
            case 3:
                arrayOncelikliTeslimatiGoster();
                break;
            case 4:
                /* Graph/BFS/DFS bolge baglantilarini göstermek icin deneysel menudededir. */
                graphYazdir();
                break;
            case 5: {
                int baslangic;
                printf("Baslangic bolge numarasi: ");
                scanf("%d", &baslangic);
                BFS(baslangic);
                break;
            }
            case 6: {
                int baslangic;
                printf("Baslangic bolge numarasi: ");
                scanf("%d", &baslangic);
                DFS(baslangic);
                break;
            }
            case 7:
                performansTestiCalistir();
                break;
            case 8: {
                char dosyaAdi[100];
                int karakter;
                printf("Dosya adi giriniz (varsayilan: dataset.txt): ");
                do {
                    karakter = getchar();
                } while (karakter != '\n' && karakter != EOF);

                if (fgets(dosyaAdi, sizeof(dosyaAdi), stdin) == NULL) {
                    strcpy(dosyaAdi, "dataset.txt");
                }
                dosyaAdi[strcspn(dosyaAdi, "\n")] = '\0';
                if (strlen(dosyaAdi) == 0) {
                    strcpy(dosyaAdi, "dataset.txt");
                }
                deneyselVeriSetiYukle(dosyaAdi);
                break;
            }
            case 9:
                deneyselVeriSetiDurumuGoster();
                break;
            case 0:
                break;
            default:
                printf("Gecersiz secim.\n");
        }
    } while (secim != 0);
}

int main(void) {
    int secim;

    sistemiBaslat();
    graphBaslat();

    do {
        /* Ana menu operasyonel kullanici icindir. */
        printf("\n===== KURYE TESLIMAT YÖNETİM SISTEMI =====\n");
        printf("1. Kurye ekle\n");
        printf("2. Kuryeleri listele\n");
        printf("3. Teslimat ekle\n");
        printf("4. Tüm teslimatları listele\n");
        printf("5. Bekleyen teslimatları listele\n");
        printf("6. Teslimat ara\n");
        printf("7. Sıradaki teslimatı kuryeye ata\n");
        printf("8. Teslimati tamamla\n");
        printf("9. Teslimati iptal et\n");
        printf("10. Kurye teslimat geçmişini göster\n");
        printf("11. Son işlemi geri al\n");
        printf("12. Deneysel veri yapısı işlemleri\n");
        printf("0. Çıkış\n");
        printf("Seçiminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Gecersiz giris.\n");
            sistemiTemizle();
            return 1;
        }

        switch (secim) {
            case 1:
                kuryeEkle();
                break;
            case 2:
                kuryeleriListele();
                break;
            case 3:
                teslimatEkle();
                break;
            case 4:
                teslimatlariListele();
                break;
            case 5:
                bekleyenTeslimatlariListele();
                break;
            case 6:
                teslimatAra();
                break;
            case 7:
                /* Kullanici "siradaki" der; sistem arkada Max Heap ile en oncelikliyi secer. */
                oncelikliTeslimatiKuryeyeAta();
                break;
            case 8:
                teslimatiTeslimEdildiYap();
                break;
            case 9:
                teslimatiIptalEt();
                break;
            case 10:
                kuryeGecmisiniGoster();
                break;
            case 11:
                sonIslemiGeriAl();
                break;
            case 12:
                deneyselMenu();
                break;
            case 0:
                printf("Programdan cikiliyor...\n");
                break;
            default:
                printf("Gecersiz secim.\n");
        }
    } while (secim != 0);

    sistemiTemizle();
    return 0;
}
