#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

GecmisNode *nodeOlustur(Teslimat teslimat) {
    GecmisNode *yeniNode = (GecmisNode *)malloc(sizeof(GecmisNode));

    if (yeniNode == NULL) {
        printf("Bellek ayrilamadi.\n");
        return NULL;
    }

    yeniNode->teslimat = teslimat;
    yeniNode->next = NULL;
    return yeniNode;
}

void gecmiseEkle(GecmisNode **head, Teslimat teslimat) {
    GecmisNode *yeniNode = nodeOlustur(teslimat);
    GecmisNode *gecici;

    if (yeniNode == NULL) {
        return;
    }

    if (*head == NULL) {
        *head = yeniNode;
        return;
    }

    gecici = *head;
    while (gecici->next != NULL) {
        gecici = gecici->next;
    }
    gecici->next = yeniNode;
}

void gecmisiYazdir(GecmisNode *head) {
    GecmisNode *gecici = head;

    if (gecici == NULL) {
        printf("Bu kuryenin teslimat gecmisi yok.\n");
        return;
    }

    printf("\nKurye teslimat gecmisi:\n");
    while (gecici != NULL) {
        printf("Teslimat ID: %d | Musteri: %s | Bolge: %s | Oncelik: %d\n",
               gecici->teslimat.id,
               gecici->teslimat.musteriAdi,
               gecici->teslimat.bolge,
               gecici->teslimat.oncelikPuani);
        gecici = gecici->next;
    }
}

void gecmisiTemizle(GecmisNode *head) {
    GecmisNode *gecici = head;

    while (gecici != NULL) {
        GecmisNode *silinecek = gecici;
        gecici = gecici->next;
        free(silinecek);
    }
}
