#include <stdio.h>
#include "stack.h"

static Islem stack[MAX_TESLIMAT];
static int tepe = -1;

static Islem bosIslem(void) {
    Islem islem = {0};
    islem.teslimatId = -1;
    islem.kuryeId = -1;
    return islem;
}

void stackBaslat(void) {
    tepe = -1;
}

int stackBosMu(void) {
    return tepe == -1;
}

int stackDoluMu(void) {
    return tepe >= MAX_TESLIMAT - 1;
}

void push(Islem islem) {
    if (stackDoluMu()) {
        printf("Stack dolu, islem kaydedilemedi.\n");
        return;
    }

    tepe++;
    stack[tepe] = islem;
}

Islem pop(void) {
    if (stackBosMu()) {
        printf("Stack bos, geri alinacak islem yok.\n");
        return bosIslem();
    }

    return stack[tepe--];
}

Islem peek(void) {
    if (stackBosMu()) {
        printf("Stack bos.\n");
        return bosIslem();
    }

    return stack[tepe];
}

void stackYazdir(void) {
    int i;

    if (stackBosMu()) {
        printf("Stack bos.\n");
        return;
    }

    printf("\nSon islemler:\n");
    for (i = tepe; i >= 0; i--) {
        printf("%s | Teslimat: %d | Kurye: %d | %d -> %d\n",
               stack[i].aciklama,
               stack[i].teslimatId,
               stack[i].kuryeId,
               stack[i].eskiDurum,
               stack[i].yeniDurum);
    }
}
