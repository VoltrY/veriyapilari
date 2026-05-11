#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "models.h"

typedef struct GecmisNode {
    Teslimat teslimat;
    struct GecmisNode *next;
} GecmisNode;

GecmisNode *nodeOlustur(Teslimat teslimat);
void gecmiseEkle(GecmisNode **head, Teslimat teslimat);
void gecmisiYazdir(GecmisNode *head);
void gecmisiTemizle(GecmisNode *head);

#endif
