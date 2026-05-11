#include <stdio.h>
#include "heap.h"

static Teslimat heap[MAX_TESLIMAT];
static int heapBoyut = 0;

static Teslimat bosTeslimat(void) {
    Teslimat t = {0};
    t.id = -1;
    t.atanmisKuryeId = -1;
    return t;
}

static void takas(Teslimat *a, Teslimat *b) {
    Teslimat gecici = *a;
    *a = *b;
    *b = gecici;
}

void heapBaslat(void) {
    heapBoyut = 0;
}

int heapBosMu(void) {
    return heapBoyut == 0;
}

int heapDoluMu(void) {
    return heapBoyut >= MAX_TESLIMAT;
}

void heapEkle(Teslimat teslimat) {
    int i;

    if (heapDoluMu()) {
        printf("Heap dolu, teslimat eklenemedi.\n");
        return;
    }

    heap[heapBoyut] = teslimat;
    i = heapBoyut;
    heapBoyut++;

    while (i > 0) {
        int ebeveyn = (i - 1) / 2;
        if (heap[ebeveyn].oncelikPuani >= heap[i].oncelikPuani) {
            break;
        }
        takas(&heap[ebeveyn], &heap[i]);
        i = ebeveyn;
    }
}

Teslimat heaptenCikar(void) {
    Teslimat enBuyuk;
    int i = 0;

    if (heapBosMu()) {
        printf("Heap bos, teslimat cikarilamadi.\n");
        return bosTeslimat();
    }

    enBuyuk = heap[0];
    heap[0] = heap[heapBoyut - 1];
    heapBoyut--;

    while (1) {
        int sol = 2 * i + 1;
        int sag = 2 * i + 2;
        int enBuyukIndex = i;

        if (sol < heapBoyut &&
            heap[sol].oncelikPuani > heap[enBuyukIndex].oncelikPuani) {
            enBuyukIndex = sol;
        }

        if (sag < heapBoyut &&
            heap[sag].oncelikPuani > heap[enBuyukIndex].oncelikPuani) {
            enBuyukIndex = sag;
        }

        if (enBuyukIndex == i) {
            break;
        }

        takas(&heap[i], &heap[enBuyukIndex]);
        i = enBuyukIndex;
    }

    return enBuyuk;
}

Teslimat heapTepe(void) {
    if (heapBosMu()) {
        printf("Heap bos.\n");
        return bosTeslimat();
    }

    return heap[0];
}

void heapYazdir(void) {
    int i;

    if (heapBosMu()) {
        printf("Heap bos.\n");
        return;
    }

    printf("\nHeap icindeki bekleyen teslimatlar:\n");
    for (i = 0; i < heapBoyut; i++) {
        printf("ID: %d | Musteri: %s | Oncelik: %d | Bolge: %s\n",
               heap[i].id,
               heap[i].musteriAdi,
               heap[i].oncelikPuani,
               heap[i].bolge);
    }
}
