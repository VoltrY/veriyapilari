#ifndef QUEUE_H
#define QUEUE_H

#include "models.h"

void queueBaslat(void);
int queueBosMu(void);
int queueDoluMu(void);
void enqueue(Teslimat teslimat);
Teslimat dequeue(void);
Teslimat queueIlkEleman(void);
int queueElemanSayisi(void);
Teslimat queueElemanGetir(int sira);
void queueYazdir(void);

#endif
