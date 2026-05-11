#ifndef MODELS_H
#define MODELS_H

#define MAX_KURYE 200
#define MAX_TESLIMAT 5000
#define MAX_BOLGE 10
#define MAX_AD 50
#define MAX_ADRES 100

typedef struct {
    int id;
    char ad[MAX_AD];
    char bolge[MAX_AD];
    int musait;             /* 1 = musait, 0 = mesgul */
    int aktifTeslimatId;    /* aktif teslimat yoksa -1 */
} Kurye;

typedef struct {
    int id;
    char musteriAdi[MAX_AD];
    char adres[MAX_ADRES];
    char bolge[MAX_AD];

    int aciliyet;           /* 1-5 arasi */
    int mesafe;
    int paketTuru;          /* 1 normal, 2 yemek, 3 saglik, 4 evrak */

    int oncelikPuani;

    int durum;              /* 0 bekliyor, 1 atandi, 2 teslim edildi, 3 iptal */
    int atanmisKuryeId;     /* atanmamissa -1 */
} Teslimat;

typedef struct {
    char aciklama[100];
    int teslimatId;
    int kuryeId;
    int eskiDurum;
    int yeniDurum;
} Islem;

#endif
