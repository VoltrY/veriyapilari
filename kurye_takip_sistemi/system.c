#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "heap.h"
#include "queue.h"
#include "stack.h"
#include "linked_list.h"

static Kurye kuryeler[MAX_KURYE];
static Teslimat teslimatlar[MAX_TESLIMAT];
static GecmisNode *kuryeGecmisleri[MAX_KURYE];
static int kuryeSayisi = 0;
static int teslimatSayisi = 0;

static Teslimat bosTeslimat(void) {
    Teslimat t = {0};
    t.id = -1;
    t.atanmisKuryeId = -1;
    return t;
}

static const char *durumMetni(int durum) {
    if (durum == 0) return "Bekliyor";
    if (durum == 1) return "Atandi";
    if (durum == 2) return "Teslim edildi";
    if (durum == 3) return "Iptal";
    return "Bilinmiyor";
}

static const char *paketMetni(int paketTuru) {
    if (paketTuru == 1) return "Normal";
    if (paketTuru == 2) return "Yemek";
    if (paketTuru == 3) return "Saglik";
    if (paketTuru == 4) return "Evrak";
    return "Bilinmiyor";
}

static void teslimatYazdir(Teslimat teslimat) {
    printf("ID: %d | Musteri: %s | Bolge: %s | Aciliyet: %d | Mesafe: %d | Paket: %s | Oncelik: %d | Durum: %s | Kurye: %d\n",
           teslimat.id,
           teslimat.musteriAdi,
           teslimat.bolge,
           teslimat.aciliyet,
           teslimat.mesafe,
           paketMetni(teslimat.paketTuru),
           teslimat.oncelikPuani,
           durumMetni(teslimat.durum),
           teslimat.atanmisKuryeId);
}

static int listeLimitiniBelirle(int toplam) {
    int secim;

    if (toplam <= 100) {
        return toplam;
    }

    printf("Teslimat sayisi cok fazla (%d). Ilk 50 kayit listelensin mi? 1-Evet 2-Hepsini listele: ", toplam);
    if (scanf("%d", &secim) != 1) {
        return 50;
    }

    if (secim == 2) {
        return toplam;
    }

    return 50;
}

static int uygunKuryeBulIndex(const char *teslimatBolgesi) {
    int i;
    int ilkMusaitIndex = -1;

    for (i = 0; i < kuryeSayisi; i++) {
        if (kuryeler[i].musait != 1) {
            continue;
        }

        if (ilkMusaitIndex == -1) {
            ilkMusaitIndex = i;
        }

        if (strcmp(kuryeler[i].bolge, teslimatBolgesi) == 0) {
            return i;
        }
    }

    return ilkMusaitIndex;
}

static void kuryeGecmisindenSonTeslimatiSil(int kuryeIndex, int teslimatId) {
    GecmisNode *gecici;
    GecmisNode *onceki = NULL;

    if (kuryeIndex < 0 || kuryeIndex >= kuryeSayisi) {
        return;
    }

    gecici = kuryeGecmisleri[kuryeIndex];
    while (gecici != NULL) {
        if (gecici->teslimat.id == teslimatId) {
            if (onceki == NULL) {
                kuryeGecmisleri[kuryeIndex] = gecici->next;
            } else {
                onceki->next = gecici->next;
            }
            free(gecici);
            return;
        }
        onceki = gecici;
        gecici = gecici->next;
    }
}

void sistemiBaslat(void) {
    int i;

    kuryeSayisi = 0;
    teslimatSayisi = 0;

    for (i = 0; i < MAX_KURYE; i++) {
        kuryeGecmisleri[i] = NULL;
    }

    heapBaslat();
    queueBaslat();
    stackBaslat();
}

void sistemiTemizle(void) {
    int i;

    for (i = 0; i < kuryeSayisi; i++) {
        gecmisiTemizle(kuryeGecmisleri[i]);
        kuryeGecmisleri[i] = NULL;
    }
}

int oncelikPuaniHesapla(int aciliyet, int mesafe, int paketTuru) {
    int paketPuani = 0;

    if (paketTuru == 1) {
        paketPuani = 10;
    } else if (paketTuru == 2) {
        paketPuani = 25;
    } else if (paketTuru == 3) {
        paketPuani = 40;
    } else if (paketTuru == 4) {
        paketPuani = 20;
    }

    return aciliyet * 50 + paketPuani - mesafe;
}

void kuryeEkle(void) {
    Kurye kurye;

    printf("Kurye ID: ");
    scanf("%d", &kurye.id);
    printf("Kurye adi: ");
    scanf(" %49[^\n]", kurye.ad);
    printf("Kurye bölgesi: ");
    scanf(" %49[^\n]", kurye.bolge);

    if (kuryeEkleParametreli(kurye.id, kurye.ad, kurye.bolge)) {
        printf("Kurye eklendi.\n");
    } else {
        printf("Kurye eklenemedi. Kapasite dolu veya ID tekrar ediyor.\n");
    }
}

int kuryeEkleParametreli(int id, const char *ad, const char *bolge) {
    Kurye kurye;

    if (kuryeSayisi >= MAX_KURYE) {
        return 0;
    }

    if (kuryeAraIndex(id) != -1) {
        return 0;
    }

    kurye.id = id;
    strncpy(kurye.ad, ad, MAX_AD - 1);
    kurye.ad[MAX_AD - 1] = '\0';
    strncpy(kurye.bolge, bolge, MAX_AD - 1);
    kurye.bolge[MAX_AD - 1] = '\0';
    kurye.musait = 1;
    kurye.aktifTeslimatId = -1;

    kuryeler[kuryeSayisi] = kurye;
    kuryeGecmisleri[kuryeSayisi] = NULL;
    kuryeSayisi++;
    return 1;
}

void kuryeleriListele(void) {
    int i;

    if (kuryeSayisi == 0) {
        printf("Kayıtlı kurye yok.\n");
        return;
    }

    printf("\nKuryeler:\n");
    for (i = 0; i < kuryeSayisi; i++) {
        printf("ID: %d | Ad: %s | Bolge: %s | Durum: %s | Aktif teslimat: %d\n",
               kuryeler[i].id,
               kuryeler[i].ad,
               kuryeler[i].bolge,
               kuryeler[i].musait ? "Musait" : "Mesgul",
               kuryeler[i].aktifTeslimatId);
    }
}

void teslimatEkle(void) {
    Teslimat teslimat;

    printf("Teslimat ID: ");
    scanf("%d", &teslimat.id);
    printf("Musteri adı: ");
    scanf(" %49[^\n]", teslimat.musteriAdi);
    printf("Adres: ");
    scanf(" %99[^\n]", teslimat.adres);
    printf("Bolge: ");
    scanf(" %49[^\n]", teslimat.bolge);
    printf("Aciliyet (1-5): ");
    scanf("%d", &teslimat.aciliyet);
    printf("Mesafe: ");
    scanf("%d", &teslimat.mesafe);
    printf("Paket turu (1 normal, 2 yemek, 3 saglik, 4 evrak): ");
    scanf("%d", &teslimat.paketTuru);

    if (teslimatEkleParametreli(teslimat.id,
                                teslimat.musteriAdi,
                                teslimat.adres,
                                teslimat.bolge,
                                teslimat.aciliyet,
                                teslimat.mesafe,
                                teslimat.paketTuru)) {
        int index = teslimatAraIndex(teslimat.id);
        printf("Teslimat eklendi. Oncelik puani: %d\n", teslimatlar[index].oncelikPuani);
    } else {
        printf("Teslimat eklenemedi. Kapasite dolu veya ID tekrar ediyor.\n");
    }
}

int teslimatEkleParametreli(int id,
                            const char *musteriAdi,
                            const char *adres,
                            const char *bolge,
                            int aciliyet,
                            int mesafe,
                            int paketTuru) {
    Teslimat teslimat;

    if (teslimatSayisi >= MAX_TESLIMAT) {
        return 0;
    }

    if (teslimatAraIndex(id) != -1) {
        return 0;
    }

    teslimat.id = id;
    strncpy(teslimat.musteriAdi, musteriAdi, MAX_AD - 1);
    teslimat.musteriAdi[MAX_AD - 1] = '\0';
    strncpy(teslimat.adres, adres, MAX_ADRES - 1);
    teslimat.adres[MAX_ADRES - 1] = '\0';
    strncpy(teslimat.bolge, bolge, MAX_AD - 1);
    teslimat.bolge[MAX_AD - 1] = '\0';
    teslimat.aciliyet = aciliyet;
    teslimat.mesafe = mesafe;
    teslimat.paketTuru = paketTuru;

    if (teslimat.aciliyet < 1) teslimat.aciliyet = 1;
    if (teslimat.aciliyet > 5) teslimat.aciliyet = 5;
    if (teslimat.mesafe < 0) teslimat.mesafe = 0;
    if (teslimat.paketTuru < 1 || teslimat.paketTuru > 4) teslimat.paketTuru = 1;

    teslimat.oncelikPuani = oncelikPuaniHesapla(teslimat.aciliyet,
                                                teslimat.mesafe,
                                                teslimat.paketTuru);
    teslimat.durum = 0;
    teslimat.atanmisKuryeId = -1;

    teslimatlar[teslimatSayisi++] = teslimat;
    enqueue(teslimat);
    heapEkle(teslimat);
    return 1;
}

void teslimatlariListele(void) {
    int i;
    int limit;

    if (teslimatSayisi == 0) {
        printf("Kayıtlı teslimat yok.\n");
        return;
    }

    limit = listeLimitiniBelirle(teslimatSayisi);
    printf("\nTüm teslimatlar:\n");
    for (i = 0; i < teslimatSayisi && i < limit; i++) {
        teslimatYazdir(teslimatlar[i]);
    }

    if (limit < teslimatSayisi) {
        printf("Toplam %d teslimatın ilk %d kaydi listelendi.\n", teslimatSayisi, limit);
    }
}

void bekleyenTeslimatlariListele(void) {
    int i;
    int bulundu = 0;
    int yazilan = 0;
    int limit = listeLimitiniBelirle(teslimatSayisi);

    printf("\nBekleyen teslimatlar:\n");
    for (i = 0; i < teslimatSayisi; i++) {
        if (teslimatlar[i].durum == 0) {
            teslimatYazdir(teslimatlar[i]);
            bulundu = 1;
            yazilan++;
            if (yazilan >= limit) {
                break;
            }
        }
    }

    if (!bulundu) {
        printf("Bekleyen teslimat yok.\n");
    } else if (yazilan >= limit && limit < teslimatSayisi) {
        printf("Listeleme %d kayit ile sinirlandi.\n", limit);
    }
}

void teslimatAra(void) {
    int teslimatId;
    int teslimatIndex;

    printf("Aranacak teslimat ID: ");
    scanf("%d", &teslimatId);

    teslimatIndex = teslimatAraIndex(teslimatId);
    if (teslimatIndex == -1) {
        printf("Teslimat bulunamadı.\n");
        return;
    }

    printf("\nTeslimat bulundu:\n");
    teslimatYazdir(teslimatlar[teslimatIndex]);
}

int teslimatAraIndex(int teslimatId) {
    int i;

    for (i = 0; i < teslimatSayisi; i++) {
        if (teslimatlar[i].id == teslimatId) {
            return i;
        }
    }

    return -1;
}

int kuryeAraIndex(int kuryeId) {
    int i;

    for (i = 0; i < kuryeSayisi; i++) {
        if (kuryeler[i].id == kuryeId) {
            return i;
        }
    }

    return -1;
}

int toplamKuryeSayisi(void) {
    return kuryeSayisi;
}

int toplamTeslimatSayisi(void) {
    return teslimatSayisi;
}

int teslimatDurumSayisi(int durum) {
    int i;
    int sayac = 0;

    for (i = 0; i < teslimatSayisi; i++) {
        if (teslimatlar[i].durum == durum) {
            sayac++;
        }
    }

    return sayac;
}

const Teslimat *teslimatDizisiAl(void) {
    return teslimatlar;
}

Teslimat arrayIleEnOncelikliBul(Teslimat arr[], int n) {
    int i;
    int enIyiIndex = -1;

    for (i = 0; i < n; i++) {
        if (arr[i].durum != 0) {
            continue;
        }

        if (enIyiIndex == -1 ||
            arr[i].oncelikPuani > arr[enIyiIndex].oncelikPuani) {
            enIyiIndex = i;
        }
    }

    if (enIyiIndex == -1) {
        return bosTeslimat();
    }

    return arr[enIyiIndex];
}

void queueSiradakiTeslimatiGoster(void) {
    int i;
    int elemanSayisi = queueElemanSayisi();

    if (elemanSayisi == 0) {
        printf("Queue bos.\n");
        return;
    }

    for (i = 0; i < elemanSayisi; i++) {
        Teslimat queueKaydi = queueElemanGetir(i);
        int teslimatIndex = teslimatAraIndex(queueKaydi.id);

        if (teslimatIndex != -1 && teslimatlar[teslimatIndex].durum == 0) {
            printf("\nQueue FIFO mantigi ile siradaki bekleyen teslimat:\n");
            teslimatYazdir(teslimatlar[teslimatIndex]);
            printf("Not: Queue FIFO mantigi ile sisteme eklenen ilk bekleyen teslimatı gösterir. Oncelik siralamasi yapmaz.\n");
            return;
        }
    }

    printf("Queue icinde bekleyen teslimat bulunamadı.\n");
}

void heapOncelikliTeslimatiGoster(void) {
    Teslimat teslimat = heapTepe();

    if (teslimat.id == -1) {
        return;
    }

    printf("\nHeap mantigi ile en oncelikli bekleyen teslimat:\n");
    teslimatYazdir(teslimat);
}

void arrayOncelikliTeslimatiGoster(void) {
    Teslimat teslimat = arrayIleEnOncelikliBul(teslimatlar, teslimatSayisi);

    if (teslimat.id == -1) {
        printf("Array ile bulunacak bekleyen teslimat yok.\n");
        return;
    }

    printf("\nArray lineer arama ile bulunan en oncelikli bekleyen teslimat:\n");
    teslimatYazdir(teslimat);
    printf("Not: Array dogru teslimatı bulur fakat her seferinde tum kayitlari gezer.\n");
}

void oncelikliTeslimatiKuryeyeAta(void) {
    int kuryeIndex;
    int teslimatIndex;
    Teslimat teslimat;
    Islem işlem;

    if (heapBosMu()) {
        printf("Bekleyen teslimat yok.\n");
        return;
    }

    do {
        /* Gercek teslimat secimi Max Heap ile yapilir. */
        teslimat = heaptenCikar();
        teslimatIndex = teslimatAraIndex(teslimat.id);

        if (teslimatIndex != -1 && teslimatlar[teslimatIndex].durum == 0) {
            break;
        }

        teslimatIndex = -1;
    } while (!heapBosMu());

    if (teslimatIndex == -1) {
        printf("Bekleyen teslimat yok.\n");
        return;
    }

    /*
     * Bolge katı gorev alani degildir. Ayni bolgede musait kurye varsa
     * once o secilir; yoksa herhangi bir musait kurye teslimata atanabilir.
     */
    kuryeIndex = uygunKuryeBulIndex(teslimatlar[teslimatIndex].bolge);
    if (kuryeIndex == -1) {
        printf("Musait kurye yok. Teslimat bekleyen listeye geri alindi.\n");
        heapEkle(teslimatlar[teslimatIndex]);
        return;
    }

    teslimatlar[teslimatIndex].durum = 1;
    teslimatlar[teslimatIndex].atanmisKuryeId = kuryeler[kuryeIndex].id;

    kuryeler[kuryeIndex].musait = 0;
    kuryeler[kuryeIndex].aktifTeslimatId = teslimatlar[teslimatIndex].id;

    strcpy(işlem.aciklama, "Teslimat atama");
    işlem.teslimatId = teslimatlar[teslimatIndex].id;
    işlem.kuryeId = kuryeler[kuryeIndex].id;
    işlem.eskiDurum = 0;
    işlem.yeniDurum = 1;
    push(işlem);

    printf("Teslimat %d, kurye %s kuryesine atandi.\n",
           teslimatlar[teslimatIndex].id,
           kuryeler[kuryeIndex].ad);
}

void teslimatiTeslimEdildiYap(void) {
    int teslimatId;
    int teslimatIndex;
    int kuryeIndex;
    Islem işlem;

    printf("Teslim edildi yapilacak teslimat ID: ");
    scanf("%d", &teslimatId);

    teslimatIndex = teslimatAraIndex(teslimatId);
    if (teslimatIndex == -1) {
        printf("Teslimat bulunamadi.\n");
        return;
    }

    if (teslimatlar[teslimatIndex].durum != 1) {
        printf("Teslimat atanmis durumda degil.\n");
        return;
    }

    kuryeIndex = kuryeAraIndex(teslimatlar[teslimatIndex].atanmisKuryeId);
    if (kuryeIndex == -1) {
        printf("Atanmış kurye bulunamadı.\n");
        return;
    }

    teslimatlar[teslimatIndex].durum = 2;
    gecmiseEkle(&kuryeGecmisleri[kuryeIndex], teslimatlar[teslimatIndex]);

    kuryeler[kuryeIndex].musait = 1;
    kuryeler[kuryeIndex].aktifTeslimatId = -1;

    strcpy(işlem.aciklama, "Teslim edildi");
    işlem.teslimatId = teslimatlar[teslimatIndex].id;
    işlem.kuryeId = kuryeler[kuryeIndex].id;
    işlem.eskiDurum = 1;
    işlem.yeniDurum = 2;
    push(işlem);

    printf("Teslimat teslim edildi olarak isaretlendi.\n");
}

void teslimatiIptalEt(void) {
    int teslimatId;
    int teslimatIndex;
    int kuryeIndex = -1;
    int eskiDurum;
    Islem işlem;

    printf("Iptal edilecek teslimat ID: ");
    scanf("%d", &teslimatId);

    teslimatIndex = teslimatAraIndex(teslimatId);
    if (teslimatIndex == -1) {
        printf("Teslimat bulunamadi.\n");
        return;
    }

    eskiDurum = teslimatlar[teslimatIndex].durum;
    if (eskiDurum == 2) {
        printf("Teslim edilmis teslimat iptal edilemez.\n");
        return;
    }

    if (eskiDurum == 3) {
        printf("Teslimat zaten iptal edilmis.\n");
        return;
    }

    if (eskiDurum == 1) {
        kuryeIndex = kuryeAraIndex(teslimatlar[teslimatIndex].atanmisKuryeId);
        if (kuryeIndex == -1) {
            printf("Atanmış kurye bulunamadı.\n");
            return;
        }

        kuryeler[kuryeIndex].musait = 1;
        kuryeler[kuryeIndex].aktifTeslimatId = -1;
    }

    strcpy(işlem.aciklama, "Teslimat iptal");
    işlem.teslimatId = teslimatlar[teslimatIndex].id;
    işlem.kuryeId = teslimatlar[teslimatIndex].atanmisKuryeId;
    işlem.eskiDurum = eskiDurum;
    işlem.yeniDurum = 3;
    push(işlem);

    teslimatlar[teslimatIndex].durum = 3;
    teslimatlar[teslimatIndex].atanmisKuryeId = -1;

    printf("Teslimat iptal edildi.\n");
}

void kuryeGecmisiniGoster(void) {
    int kuryeId;
    int kuryeIndex;

    printf("Kurye ID: ");
    scanf("%d", &kuryeId);

    kuryeIndex = kuryeAraIndex(kuryeId);
    if (kuryeIndex == -1) {
        printf("Kurye bulunamadı.\n");
        return;
    }

    printf("Kurye: %s\n", kuryeler[kuryeIndex].ad);
    gecmisiYazdir(kuryeGecmisleri[kuryeIndex]);
}

void sonIslemiGeriAl(void) {
    Islem işlem = pop();
    int teslimatIndex;
    int kuryeIndex;

    if (işlem.teslimatId == -1) {
        return;
    }

    teslimatIndex = teslimatAraIndex(işlem.teslimatId);
    if (teslimatIndex == -1) {
        printf("Geri alma icin gerekli kayıt bulunamadı.\n");
        return;
    }

    kuryeIndex = -1;
    if (işlem.kuryeId != -1) {
        kuryeIndex = kuryeAraIndex(işlem.kuryeId);
        if (kuryeIndex == -1) {
            printf("Geri alma icin gerekli kayıt bulunamadı.\n");
            return;
        }
    }

    if (işlem.eskiDurum == 0 && işlem.yeniDurum == 1) {
        teslimatlar[teslimatIndex].durum = 0;
        teslimatlar[teslimatIndex].atanmisKuryeId = -1;
        kuryeler[kuryeIndex].musait = 1;
        kuryeler[kuryeIndex].aktifTeslimatId = -1;
        heapEkle(teslimatlar[teslimatIndex]);
        printf("Atama işlemi geri alindi. Teslimat tekrar bekliyor.\n");
        return;
    }

    if (işlem.eskiDurum == 1 && işlem.yeniDurum == 2) {
        teslimatlar[teslimatIndex].durum = 1;
        teslimatlar[teslimatIndex].atanmisKuryeId = işlem.kuryeId;
        kuryeler[kuryeIndex].musait = 0;
        kuryeler[kuryeIndex].aktifTeslimatId = işlem.teslimatId;
        kuryeGecmisindenSonTeslimatiSil(kuryeIndex, işlem.teslimatId);
        printf("Teslim edildi işlemi geri alindi. Teslimat tekrar atanmis durumda.\n");
        return;
    }

    if (işlem.yeniDurum == 3) {
        teslimatlar[teslimatIndex].durum = işlem.eskiDurum;
        teslimatlar[teslimatIndex].atanmisKuryeId = işlem.kuryeId;

        if (işlem.eskiDurum == 0) {
            teslimatlar[teslimatIndex].atanmisKuryeId = -1;
            heapEkle(teslimatlar[teslimatIndex]);
            printf("Iptal işlemi geri alindi. Teslimat tekrar bekliyor.\n");
            return;
        }

        if (işlem.eskiDurum == 1) {
            kuryeler[kuryeIndex].musait = 0;
            kuryeler[kuryeIndex].aktifTeslimatId = işlem.teslimatId;
            printf("Iptal işlemi geri alindi. Teslimat tekrar atanmis durumda.\n");
            return;
        }
    }

    printf("Bu işlem tipi icin geri alma tanimli degil.\n");
}
