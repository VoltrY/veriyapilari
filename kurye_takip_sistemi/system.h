#ifndef SYSTEM_H
#define SYSTEM_H

#include "models.h"

void sistemiBaslat(void);
void sistemiTemizle(void);

void kuryeEkle(void);
void kuryeleriListele(void);
int kuryeEkleParametreli(int id, const char *ad, const char *bolge);

void teslimatEkle(void);
void teslimatlariListele(void);
void bekleyenTeslimatlariListele(void);
void teslimatAra(void);
int teslimatEkleParametreli(int id,
                            const char *musteriAdi,
                            const char *adres,
                            const char *bolge,
                            int aciliyet,
                            int mesafe,
                            int paketTuru);

int teslimatAraIndex(int teslimatId);
int kuryeAraIndex(int kuryeId);
Teslimat arrayIleEnOncelikliBul(Teslimat arr[], int n);

int toplamKuryeSayisi(void);
int toplamTeslimatSayisi(void);
int teslimatDurumSayisi(int durum);
const Teslimat *teslimatDizisiAl(void);

void queueSiradakiTeslimatiGoster(void);
void heapOncelikliTeslimatiGoster(void);
void arrayOncelikliTeslimatiGoster(void);

void oncelikliTeslimatiKuryeyeAta(void);
void teslimatiTeslimEdildiYap(void);
void teslimatiIptalEt(void);

void kuryeGecmisiniGoster(void);
void sonIslemiGeriAl(void);

int oncelikPuaniHesapla(int aciliyet, int mesafe, int paketTuru);

#endif
