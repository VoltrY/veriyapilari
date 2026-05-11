#include <stdio.h>
#include "queue.h"

static Teslimat queue[MAX_TESLIMAT];
static int on = 0;
static int arka = -1;
static int elemanSayisi = 0;

static Teslimat bosTeslimat(void) {
    Teslimat t = {0};
    t.id = -1;
    t.atanmisKuryeId = -1;
    return t;
}

void queueBaslat(void) {
    on = 0;
    arka = -1;
    elemanSayisi = 0;
}

int queueBosMu(void) {
    return elemanSayisi == 0;
}

int queueDoluMu(void) {
    return elemanSayisi >= MAX_TESLIMAT;
}

void enqueue(Teslimat teslimat) {
    if (queueDoluMu()) {
        printf("Queue dolu, teslimat eklenemedi.\n");
        return;
    }

    arka = (arka + 1) % MAX_TESLIMAT;
    queue[arka] = teslimat;
    elemanSayisi++;
}

Teslimat dequeue(void) {
    Teslimat teslimat;

    if (queueBosMu()) {
        printf("Queue bos, teslimat cikarilamadi.\n");
        return bosTeslimat();
    }

    teslimat = queue[on];
    on = (on + 1) % MAX_TESLIMAT;
    elemanSayisi--;
    return teslimat;
}

Teslimat queueIlkEleman(void) {
    if (queueBosMu()) {
        printf("Queue bos.\n");
        return bosTeslimat();
    }

    return queue[on];
}

int queueElemanSayisi(void) {
    return elemanSayisi;
}

Teslimat queueElemanGetir(int sira) {
    int index;

    if (sira < 0 || sira >= elemanSayisi) {
        return bosTeslimat();
    }

    index = (on + sira) % MAX_TESLIMAT;
    return queue[index];
}

void queueYazdir(void) {
    int i;

    if (queueBosMu()) {
        printf("Queue bos.\n");
        return;
    }

    printf("\nQueue icindeki teslimatlar:\n");
    for (i = 0; i < elemanSayisi; i++) {
        int index = (on + i) % MAX_TESLIMAT;
        printf("ID: %d | Musteri: %s | Oncelik: %d | Bolge: %s\n",
               queue[index].id,
               queue[index].musteriAdi,
               queue[index].oncelikPuani,
               queue[index].bolge);
    }
}
