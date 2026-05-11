#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "performance.h"
#include "models.h"
#include "system.h"

static int rastgeleOncelik(void) {
    int aciliyet = rand() % 5 + 1;
    int mesafe = rand() % 40 + 1;
    int paketTuru = rand() % 4 + 1;
    int paketPuani = 10;

    if (paketTuru == 2) paketPuani = 25;
    if (paketTuru == 3) paketPuani = 40;
    if (paketTuru == 4) paketPuani = 20;

    return aciliyet * 50 + paketPuani - mesafe;
}

static void teslimatlariUret(Teslimat *arr, int n) {
    int i;

    for (i = 0; i < n; i++) {
        arr[i].id = i + 1;
        arr[i].oncelikPuani = rastgeleOncelik();
        arr[i].durum = 0;
        arr[i].atanmisKuryeId = -1;
    }
}

static Teslimat arrayIleMaxBul(Teslimat *arr, int n) {
    int i;
    int enIyi = 0;

    for (i = 1; i < n; i++) {
        if (arr[i].oncelikPuani > arr[enIyi].oncelikPuani) {
            enIyi = i;
        }
    }

    return arr[enIyi];
}

static Teslimat arrayIleMaxBulConst(const Teslimat *arr, int n) {
    int i;
    int enIyi = -1;
    Teslimat bos = {0};

    bos.id = -1;
    bos.atanmisKuryeId = -1;

    for (i = 0; i < n; i++) {
        if (arr[i].durum != 0) {
            continue;
        }

        if (enIyi == -1 || arr[i].oncelikPuani > arr[enIyi].oncelikPuani) {
            enIyi = i;
        }
    }

    if (enIyi == -1) {
        return bos;
    }

    return arr[enIyi];
}

static void heapTakas(Teslimat *a, Teslimat *b) {
    Teslimat temp = *a;
    *a = *b;
    *b = temp;
}

static void heapEkleYerel(Teslimat *heap, int *boyut, Teslimat teslimat) {
    int i = *boyut;

    heap[i] = teslimat;
    (*boyut)++;

    while (i > 0) {
        int ebeveyn = (i - 1) / 2;
        if (heap[ebeveyn].oncelikPuani >= heap[i].oncelikPuani) {
            break;
        }
        heapTakas(&heap[ebeveyn], &heap[i]);
        i = ebeveyn;
    }
}

static Teslimat heaptenCikarYerel(Teslimat *heap, int *boyut) {
    Teslimat max = heap[0];
    int i = 0;

    heap[0] = heap[*boyut - 1];
    (*boyut)--;

    while (1) {
        int sol = 2 * i + 1;
        int sag = 2 * i + 2;
        int enBuyuk = i;

        if (sol < *boyut && heap[sol].oncelikPuani > heap[enBuyuk].oncelikPuani) {
            enBuyuk = sol;
        }
        if (sag < *boyut && heap[sag].oncelikPuani > heap[enBuyuk].oncelikPuani) {
            enBuyuk = sag;
        }
        if (enBuyuk == i) {
            break;
        }
        heapTakas(&heap[i], &heap[enBuyuk]);
        i = enBuyuk;
    }

    return max;
}

static void tekTestCalistir(int n) {
    Teslimat *arr = (Teslimat *)malloc(sizeof(Teslimat) * n);
    Teslimat *heap = (Teslimat *)malloc(sizeof(Teslimat) * n);
    Teslimat arraySonuc;
    Teslimat heapSonuc;
    Teslimat queueSonuc;
    clock_t basla, bitir;
    double arraySure, heapSure, queueSure;
    int heapBoyut = 0;
    int i;

    if (arr == NULL || heap == NULL) {
        printf("Performans testi icin bellek ayrilamadi.\n");
        free(arr);
        free(heap);
        return;
    }

    teslimatlariUret(arr, n);

    for (i = 0; i < n; i++) {
        heapEkleYerel(heap, &heapBoyut, arr[i]);
    }

    basla = clock();
    arraySonuc = arrayIleMaxBul(arr, n);
    bitir = clock();
    arraySure = (double)(bitir - basla) / CLOCKS_PER_SEC;

    basla = clock();
    heapSonuc = heaptenCikarYerel(heap, &heapBoyut);
    bitir = clock();
    heapSure = (double)(bitir - basla) / CLOCKS_PER_SEC;

    basla = clock();
    queueSonuc = arr[0];
    bitir = clock();
    queueSure = (double)(bitir - basla) / CLOCKS_PER_SEC;

    printf("\nVeri Sayisi: %d\n", n);
    printf("Array Lineer Arama Suresi: %.8f saniye\n", arraySure);
    printf("Heap Extract Max Suresi: %.8f saniye\n", heapSure);
    printf("Queue Dequeue Suresi: %.8f saniye\n", queueSure);
    printf("Array sonucu ID: %d | Oncelik: %d\n", arraySonuc.id, arraySonuc.oncelikPuani);
    printf("Heap sonucu ID: %d | Oncelik: %d\n", heapSonuc.id, heapSonuc.oncelikPuani);
    printf("Queue sonucu ID: %d | Oncelik: %d\n", queueSonuc.id, queueSonuc.oncelikPuani);
    printf("Yorum: Queue hizlidir fakat onceligi dikkate almaz. Array dogru sonucu bulur fakat tum diziyi gezer. Heap oncelikli secim icin daha uygundur.\n");

    free(arr);
    free(heap);
}

static void mevcutVeriTestiCalistir(void) {
    const Teslimat *arr = teslimatDizisiAl();
    int n = toplamTeslimatSayisi();
    int bekleyen = teslimatDurumSayisi(0);
    Teslimat *heap;
    Teslimat arraySonuc;
    Teslimat heapSonuc;
    Teslimat queueSonuc;
    clock_t basla, bitir;
    double arraySure, heapSure, queueSure;
    int heapBoyut = 0;
    int i;

    if (n == 0 || bekleyen == 0) {
        return;
    }

    heap = (Teslimat *)malloc(sizeof(Teslimat) * bekleyen);
    if (heap == NULL) {
        printf("Mevcut veri testi icin bellek ayrilamadi.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        if (arr[i].durum == 0) {
            heapEkleYerel(heap, &heapBoyut, arr[i]);
        }
    }

    basla = clock();
    arraySonuc = arrayIleMaxBulConst(arr, n);
    bitir = clock();
    arraySure = (double)(bitir - basla) / CLOCKS_PER_SEC;

    basla = clock();
    heapSonuc = heaptenCikarYerel(heap, &heapBoyut);
    bitir = clock();
    heapSure = (double)(bitir - basla) / CLOCKS_PER_SEC;

    basla = clock();
    queueSonuc = arr[0];
    bitir = clock();
    queueSure = (double)(bitir - basla) / CLOCKS_PER_SEC;

    printf("\nMevcut sistem verisi ile test\n");
    printf("Toplam Teslimat: %d | Bekleyen Teslimat: %d\n", n, bekleyen);
    printf("Array Lineer Arama Suresi: %.8f saniye\n", arraySure);
    printf("Heap Extract Max Suresi: %.8f saniye\n", heapSure);
    printf("Queue Ilk Eleman Suresi: %.8f saniye\n", queueSure);
    printf("Array sonucu ID: %d | Oncelik: %d\n", arraySonuc.id, arraySonuc.oncelikPuani);
    printf("Heap sonucu ID: %d | Oncelik: %d\n", heapSonuc.id, heapSonuc.oncelikPuani);
    printf("Queue sonucu ID: %d | Oncelik: %d\n", queueSonuc.id, queueSonuc.oncelikPuani);

    free(heap);
}

void performansTestiCalistir(void) {
    mevcutVeriTestiCalistir();
    printf("\nSentetik veri testleri:\n");
    srand((unsigned int)time(NULL));
    tekTestCalistir(100);
    tekTestCalistir(1000);
    tekTestCalistir(5000);
}
