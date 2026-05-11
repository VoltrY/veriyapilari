#include <stdio.h>
#include "graph.h"
#include "models.h"

#define BOLGE_SAYISI 6

static int graph[MAX_BOLGE][MAX_BOLGE];
static const char *bolgeAdlari[BOLGE_SAYISI] = {
    "Kizilay",
    "Sihhiye",
    "Ulus",
    "Bahcelievler",
    "Emek",
    "Cankaya"
};

static int gecerliBolgeMi(int bolge) {
    return bolge >= 0 && bolge < BOLGE_SAYISI;
}

static void DFSRecursive(int dugum, int ziyaretEdildi[]) {
    int i;

    ziyaretEdildi[dugum] = 1;
    printf("%s ", bolgeAdlari[dugum]);

    for (i = 0; i < BOLGE_SAYISI; i++) {
        if (graph[dugum][i] == 1 && !ziyaretEdildi[i]) {
            DFSRecursive(i, ziyaretEdildi);
        }
    }
}

void graphBaslat(void) {
    int i, j;

    for (i = 0; i < MAX_BOLGE; i++) {
        for (j = 0; j < MAX_BOLGE; j++) {
            graph[i][j] = 0;
        }
    }

    kenarEkle(0, 1);
    kenarEkle(1, 2);
    kenarEkle(0, 5);
    kenarEkle(5, 3);
    kenarEkle(3, 4);
    kenarEkle(4, 1);
}

void kenarEkle(int kaynak, int hedef) {
    if (!gecerliBolgeMi(kaynak) || !gecerliBolgeMi(hedef)) {
        printf("Gecersiz bolge numarasi.\n");
        return;
    }

    graph[kaynak][hedef] = 1;
    graph[hedef][kaynak] = 1;
}

void graphYazdir(void) {
    int i, j;

    printf("\nBolge listesi:\n");
    for (i = 0; i < BOLGE_SAYISI; i++) {
        printf("%d - %s\n", i, bolgeAdlari[i]);
    }

    printf("\nAdjacency matrix:\n    ");
    for (i = 0; i < BOLGE_SAYISI; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < BOLGE_SAYISI; i++) {
        printf("%d | ", i);
        for (j = 0; j < BOLGE_SAYISI; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void BFS(int baslangic) {
    int ziyaretEdildi[MAX_BOLGE] = {0};
    int kuyruk[MAX_BOLGE];
    int on = 0;
    int arka = 0;
    int i;

    if (!gecerliBolgeMi(baslangic)) {
        printf("Gecersiz baslangic bolgesi.\n");
        return;
    }

    ziyaretEdildi[baslangic] = 1;
    kuyruk[arka++] = baslangic;

    printf("BFS sirasi: ");
    while (on < arka) {
        int dugum = kuyruk[on++];
        printf("%s ", bolgeAdlari[dugum]);

        for (i = 0; i < BOLGE_SAYISI; i++) {
            if (graph[dugum][i] == 1 && !ziyaretEdildi[i]) {
                ziyaretEdildi[i] = 1;
                kuyruk[arka++] = i;
            }
        }
    }
    printf("\n");
}

void DFS(int baslangic) {
    int ziyaretEdildi[MAX_BOLGE] = {0};

    if (!gecerliBolgeMi(baslangic)) {
        printf("Gecersiz baslangic bolgesi.\n");
        return;
    }

    printf("DFS sirasi: ");
    DFSRecursive(baslangic, ziyaretEdildi);
    printf("\n");
}
